#include "bridge_core.h"

#define BRIDGE_TX_RING_MASK ((uint16_t)(BRIDGE_TX_RING_SIZE - 1U))

static const uint32_t k_tme_mask[3] = {CAN_TSR_TME0, CAN_TSR_TME1, CAN_TSR_TME2};
static const uint32_t k_rqcp_mask[3] = {CAN_TSR_RQCP0, CAN_TSR_RQCP1, CAN_TSR_RQCP2};
static const uint32_t k_txok_mask[3] = {CAN_TSR_TXOK0, CAN_TSR_TXOK1, CAN_TSR_TXOK2};
static const uint32_t k_abrq_mask[3] = {CAN_TSR_ABRQ0, CAN_TSR_ABRQ1, CAN_TSR_ABRQ2};

static uint32_t elapsed_ms_since(uint32_t now_ms, uint32_t then_ms)
{
    int32_t diff = (int32_t)(now_ms - then_ms);
    return (diff > 0) ? (uint32_t)diff : 0U;
}

static void drop_stale_head_locked(struct bridge_port *port, uint32_t now_ms)
{
    while (port->tx_ring.count > 0U) {
        uint32_t age_ms =
            elapsed_ms_since(now_ms, port->tx_ring.frames[port->tx_ring.tail].rx_tick_ms);
        if (age_ms < BRIDGE_TX_FRAME_MAX_AGE_MS) {
            break;
        }
        port->tx_ring.tail = (uint16_t)((port->tx_ring.tail + 1U) & BRIDGE_TX_RING_MASK);
        port->tx_ring.count--;
        port->stats->tx_dropped_stale++;
    }
}

static void zero_bytes(void *ptr, uint32_t size)
{
    uint8_t *p = (uint8_t *)ptr;
    for (uint32_t i = 0U; i < size; i++) {
        p[i] = 0U;
    }
}

static void bxcan_enter_init(CAN_TypeDef *can, uint32_t timeout_loops)
{
    uint32_t loops = timeout_loops;

    can->MCR &= ~CAN_MCR_SLEEP;
    while (((can->MSR & CAN_MSR_SLAK) != 0U) && (loops > 0U)) {
        loops--;
    }

    can->MCR |= CAN_MCR_INRQ;
    loops = timeout_loops;
    while (((can->MSR & CAN_MSR_INAK) == 0U) && (loops > 0U)) {
        loops--;
    }
}

static void bxcan_configure_core(CAN_TypeDef *can, uint32_t btr_val)
{
    /*
     * INRQ=1: keep in init mode while configuring BTR and filters.
     * TXFP=1: chronological FIFO transmission order across the 3 mailboxes.
     * ABOM=1: automatic hardware Bus-Off recovery after 128 x 11 recessive bits.
     * DBF=1:  freeze CAN reception/transmission when core is halted on SWD.
     */
    can->MCR = CAN_MCR_INRQ | CAN_MCR_TXFP | CAN_MCR_ABOM | CAN_MCR_DBF;
    can->BTR = btr_val;

    /* Enable only RX FIFO0 pending and TX mailbox empty interrupts (avoid error ISR storms). */
    can->IER = CAN_IER_FMPIE0 | CAN_IER_TMEIE;
}

static uint8_t bxcan_leave_init(CAN_TypeDef *can, uint32_t timeout_loops)
{
    uint32_t loops = timeout_loops;

    can->MCR &= ~CAN_MCR_INRQ;
    while (((can->MSR & CAN_MSR_INAK) != 0U) && (loops > 0U)) {
        loops--;
    }

    return ((can->MSR & CAN_MSR_INAK) == 0U) ? 1U : 0U;
}

static uint8_t try_load_one_mailbox_locked(struct bridge_port *dst,
                                           const struct can_raw_frame *frame, uint32_t now_ms)
{
    CAN_TypeDef *can = dst->can;
    uint32_t tsr = can->TSR;

    for (uint8_t k = 0U; k < 3U; k++) {
        if (((tsr & k_tme_mask[k]) != 0U) && ((tsr & k_rqcp_mask[k]) == 0U) &&
            (dst->mb_in_use[k] == 0U)) {
            CAN_TxMailBox_TypeDef *mb = &can->sTxMailBox[k];

            mb->TDTR = (uint32_t)(frame->dlc & 0x0FU);
            mb->TDLR = frame->dlr;
            mb->TDHR = frame->dhr;
            mb->TIR = (frame->tir & ~CAN_TI0R_TXRQ) | CAN_TI0R_TXRQ;

            dst->mb_in_use[k] = 1U;
            dst->mb_aborting[k] = 0U;
            dst->mb_submit_ms[k] = now_ms;
            return 1U;
        }
    }

    return 0U;
}

static void pump_tx_locked(struct bridge_port *dst, uint32_t now_ms)
{
    drop_stale_head_locked(dst, now_ms);

    while (dst->tx_ring.count > 0U) {
        const struct can_raw_frame *head_frame = &dst->tx_ring.frames[dst->tx_ring.tail];

        if (try_load_one_mailbox_locked(dst, head_frame, now_ms) == 0U) {
            break;
        }

        dst->tx_ring.tail = (uint16_t)((dst->tx_ring.tail + 1U) & BRIDGE_TX_RING_MASK);
        dst->tx_ring.count--;
    }
}

static void port_housekeeping_1ms(struct bridge_port *port, uint32_t now_ms)
{
    CAN_TypeDef *can = port->can;
    struct bridge_port_stats *stats = port->stats;
    uint32_t irq_state = bridge_irq_lock();
    uint32_t esr = can->ESR;
    uint32_t msr = can->MSR;
    uint32_t tsr = can->TSR;
    uint8_t tec = (uint8_t)((esr & CAN_ESR_TEC_Msk) >> CAN_ESR_TEC_Pos);
    uint8_t rec = (uint8_t)((esr & CAN_ESR_REC_Msk) >> CAN_ESR_REC_Pos);
    uint32_t abrq = 0U;

    stats->last_esr = esr;
    if (tec > stats->max_tec) {
        stats->max_tec = tec;
    }
    if (rec > stats->max_rec) {
        stats->max_rec = rec;
    }
    stats->waiting_sync = ((msr & CAN_MSR_INAK) != 0U) ? 1U : 0U;

    for (uint8_t k = 0U; k < 3U; k++) {
        if (((tsr & k_tme_mask[k]) != 0U) && ((tsr & k_rqcp_mask[k]) == 0U)) {
            port->mb_in_use[k] = 0U;
            port->mb_aborting[k] = 0U;
        }
    }

    if (((esr & CAN_ESR_BOFF) != 0U) || ((msr & CAN_MSR_INAK) != 0U)) {
        if (((esr & CAN_ESR_BOFF) != 0U) && (stats->in_bus_off == 0U)) {
            stats->in_bus_off = 1U;
            stats->bus_off_events++;
        }

        for (uint8_t k = 0U; k < 3U; k++) {
            if (((tsr & k_tme_mask[k]) == 0U) && (port->mb_aborting[k] == 0U)) {
                port->mb_aborting[k] = 1U;
                stats->tx_aborted_busoff++;
                abrq |= k_abrq_mask[k];
            }
        }
        if (abrq != 0U) {
            bxcan_write_tsr_abrq(can, abrq);
        }

        if (port->tx_ring.count > 0U) {
            if ((esr & CAN_ESR_BOFF) != 0U) {
                stats->tx_dropped_busoff += port->tx_ring.count;
            } else {
                stats->tx_dropped_sync += port->tx_ring.count;
            }
            port->tx_ring.head = 0U;
            port->tx_ring.tail = 0U;
            port->tx_ring.count = 0U;
        }

        bridge_irq_unlock(irq_state);
        return;
    }

    if (stats->in_bus_off != 0U) {
        stats->in_bus_off = 0U;
        stats->bus_off_recoveries++;
    }

    for (uint8_t k = 0U; k < 3U; k++) {
        if ((port->mb_in_use[k] != 0U) && ((tsr & k_tme_mask[k]) == 0U) &&
            (port->mb_aborting[k] == 0U)) {
            uint32_t elapsed_ms = elapsed_ms_since(now_ms, port->mb_submit_ms[k]);
            if (elapsed_ms >= BRIDGE_TX_MAILBOX_TIMEOUT_MS) {
                port->mb_aborting[k] = 1U;
                stats->tx_aborted_timeout++;
                abrq |= k_abrq_mask[k];
            }
        }
    }
    if (abrq != 0U) {
        bxcan_write_tsr_abrq(can, abrq);
    }

    pump_tx_locked(port, now_ms);
    bridge_irq_unlock(irq_state);
}

void bridge_init_state(struct bridge_ctx *ctx, CAN_TypeDef *can1, CAN_TypeDef *can2,
                       struct bridge_diag *diag)
{
    zero_bytes(ctx, (uint32_t)sizeof(*ctx));
    zero_bytes(diag, (uint32_t)sizeof(*diag));

    diag->magic = BRIDGE_DIAG_MAGIC;
    diag->version = BRIDGE_FW_VERSION;
    diag->bitrate_bps = CAN_BITRATE_BPS;

    ctx->diag = diag;
    ctx->port[0].can = can1;
    ctx->port[0].stats = &diag->port[0];
    ctx->port[1].can = can2;
    ctx->port[1].stats = &diag->port[1];
}

void bridge_can_hw_init_pair(struct bridge_ctx *ctx, uint32_t btr_val, uint32_t timeout_loops)
{
    CAN_TypeDef *can1 = ctx->port[0].can;
    CAN_TypeDef *can2 = ctx->port[1].can;
    const uint32_t bank_mask = (1U << 0U) | (1U << 14U);
    uint8_t synced;

    bxcan_enter_init(can1, timeout_loops);
    bxcan_configure_core(can1, btr_val);

    bxcan_enter_init(can2, timeout_loops);
    bxcan_configure_core(can2, btr_val);

    /*
     * Configure shared bxCAN filter banks via CAN1 (master):
     *   CAN2SB = 14 -> banks 0..13 for CAN1, banks 14..27 for CAN2.
     *   Bank 0  (CAN1) & Bank 14 (CAN2): 32-bit mask mode, FR1=0, FR2=0 -> accept all frames.
     */
    can1->FMR = (can1->FMR & ~CAN_FMR_CAN2SB_Msk) | (14U << CAN_FMR_CAN2SB_Pos) | CAN_FMR_FINIT;
    can1->FA1R &= ~bank_mask;
    can1->FS1R |= bank_mask;
    can1->FM1R &= ~bank_mask;
    can1->FFA1R &= ~bank_mask;

    can1->sFilterRegister[0].FR1 = 0U;
    can1->sFilterRegister[0].FR2 = 0U;
    can1->sFilterRegister[14].FR1 = 0U;
    can1->sFilterRegister[14].FR2 = 0U;

    can1->FA1R |= bank_mask;
    can1->FMR &= ~CAN_FMR_FINIT;

    /* Leave init on CAN1 first so protected inner bus enters service regardless of CAN2 short. */
    synced = bxcan_leave_init(can1, timeout_loops);
    ctx->port[0].stats->waiting_sync = (synced == 0U) ? 1U : 0U;

    synced = bxcan_leave_init(can2, timeout_loops);
    ctx->port[1].stats->waiting_sync = (synced == 0U) ? 1U : 0U;
}

void bridge_enqueue_and_kick(struct bridge_port *dst, const struct can_raw_frame *frame,
                             uint32_t now_ms)
{
    uint32_t irq_state = bridge_irq_lock();
    uint32_t esr = dst->can->ESR;
    uint32_t msr = dst->can->MSR;

    if ((esr & CAN_ESR_BOFF) != 0U) {
        dst->stats->tx_dropped_busoff++;
        bridge_irq_unlock(irq_state);
        return;
    }

    if ((msr & CAN_MSR_INAK) != 0U) {
        dst->stats->tx_dropped_sync++;
        bridge_irq_unlock(irq_state);
        return;
    }

    if ((dst->tx_ring.count == 0U) && (try_load_one_mailbox_locked(dst, frame, now_ms) != 0U)) {
        bridge_irq_unlock(irq_state);
        return;
    }

    if (dst->tx_ring.count >= BRIDGE_TX_RING_SIZE) {
        dst->tx_ring.tail = (uint16_t)((dst->tx_ring.tail + 1U) & BRIDGE_TX_RING_MASK);
        dst->tx_ring.count--;
        dst->stats->tx_ring_overwrites++;
    }

    dst->tx_ring.frames[dst->tx_ring.head] = *frame;
    dst->tx_ring.head = (uint16_t)((dst->tx_ring.head + 1U) & BRIDGE_TX_RING_MASK);
    dst->tx_ring.count++;

    if (dst->tx_ring.count > dst->stats->tx_ring_high_water) {
        dst->stats->tx_ring_high_water = dst->tx_ring.count;
    }

    pump_tx_locked(dst, now_ms);
    bridge_irq_unlock(irq_state);
}

void bridge_on_rx0_isr(struct bridge_ctx *ctx, uint8_t src_idx, uint32_t now_ms)
{
    struct bridge_port *src = &ctx->port[src_idx];
    struct bridge_port *dst = &ctx->port[(uint8_t)(src_idx ^ 1U)];
    uint32_t count = 0U;

    while (((src->can->RF0R & CAN_RF0R_FMP0_Msk) != 0U) && (count < 8U)) {
        uint32_t rf0r = src->can->RF0R;
        struct can_raw_frame frame;

        if ((rf0r & CAN_RF0R_FOVR0) != 0U) {
            src->stats->rx_hw_overruns++;
        }

        frame.tir = src->can->sFIFOMailBox[0].RIR & ~CAN_TI0R_TXRQ;
        frame.dlc = (uint8_t)(src->can->sFIFOMailBox[0].RDTR & CAN_RDT0R_DLC_Msk);
        frame.dlr = src->can->sFIFOMailBox[0].RDLR;
        frame.dhr = src->can->sFIFOMailBox[0].RDHR;
        frame.rx_tick_ms = now_ms;

        bxcan_write_rf0r_rcw1(src->can,
                              CAN_RF0R_RFOM0 | (rf0r & (CAN_RF0R_FOVR0 | CAN_RF0R_FULL0)));
        src->stats->rx_frames++;
        count++;

        bridge_enqueue_and_kick(dst, &frame, now_ms);
    }
}

void bridge_on_tx_isr(struct bridge_ctx *ctx, uint8_t port_idx, uint32_t now_ms)
{
    struct bridge_port *port = &ctx->port[port_idx];
    CAN_TypeDef *can = port->can;
    uint32_t irq_state = bridge_irq_lock();
    uint32_t tsr = can->TSR;
    uint32_t rqcp_clear = 0U;

    for (uint8_t k = 0U; k < 3U; k++) {
        if ((tsr & k_rqcp_mask[k]) != 0U) {
            if ((tsr & k_txok_mask[k]) != 0U) {
                port->stats->tx_ok++;
            } else if (port->mb_aborting[k] == 0U) {
                port->stats->tx_err++;
            }
            port->mb_in_use[k] = 0U;
            port->mb_aborting[k] = 0U;
            rqcp_clear |= k_rqcp_mask[k];
        }
    }

    if (rqcp_clear != 0U) {
        bxcan_write_tsr_rcw1(can, rqcp_clear);
    }

    if (((can->ESR & CAN_ESR_BOFF) == 0U) && ((can->MSR & CAN_MSR_INAK) == 0U)) {
        pump_tx_locked(port, now_ms);
    }

    bridge_irq_unlock(irq_state);
}

void bridge_housekeeping_1ms(struct bridge_ctx *ctx, uint32_t now_ms)
{
    ctx->diag->uptime_ms = now_ms;
    port_housekeeping_1ms(&ctx->port[0], now_ms);
    port_housekeeping_1ms(&ctx->port[1], now_ms);
}
