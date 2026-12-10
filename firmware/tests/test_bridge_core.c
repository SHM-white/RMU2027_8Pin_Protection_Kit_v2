#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "bridge_core.h"

static uint32_t g_irq_state = 0U;
static int g_irq_lock_depth = 0;
static uint32_t g_last_tsr_write = 0U;
static uint32_t g_last_rf0r_write = 0U;

uint32_t bridge_irq_lock(void)
{
    uint32_t prev = g_irq_state;
    g_irq_state = 1U;
    g_irq_lock_depth++;
    return prev;
}

void bridge_irq_unlock(uint32_t primask)
{
    assert(g_irq_lock_depth > 0);
    g_irq_lock_depth--;
    g_irq_state = primask;
}

void bxcan_write_tsr_rcw1(CAN_TypeDef *can, uint32_t val)
{
    g_last_tsr_write = val;
    if ((val & CAN_TSR_RQCP0) != 0U) {
        can->TSR &= ~(CAN_TSR_RQCP0 | CAN_TSR_TXOK0);
    }
    if ((val & CAN_TSR_RQCP1) != 0U) {
        can->TSR &= ~(CAN_TSR_RQCP1 | CAN_TSR_TXOK1);
    }
    if ((val & CAN_TSR_RQCP2) != 0U) {
        can->TSR &= ~(CAN_TSR_RQCP2 | CAN_TSR_TXOK2);
    }
}

void bxcan_write_tsr_abrq(CAN_TypeDef *can, uint32_t val)
{
    g_last_tsr_write = val;
    can->TSR |= (val & (CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2));
}

void bxcan_write_rf0r_rcw1(CAN_TypeDef *can, uint32_t val)
{
    g_last_rf0r_write = val;
    if ((val & CAN_RF0R_RFOM0) != 0U) {
        uint32_t fmp = can->RF0R & CAN_RF0R_FMP0_Msk;
        if (fmp > 0U) {
            can->RF0R = (can->RF0R & ~CAN_RF0R_FMP0_Msk) | ((fmp - 1U) & CAN_RF0R_FMP0_Msk);
        }
    }
    if ((val & CAN_RF0R_FOVR0) != 0U) {
        can->RF0R &= ~CAN_RF0R_FOVR0;
    }
    if ((val & CAN_RF0R_FULL0) != 0U) {
        can->RF0R &= ~CAN_RF0R_FULL0;
    }
}

static void reset_hw(CAN_TypeDef *can1, CAN_TypeDef *can2)
{
    memset(can1, 0, sizeof(*can1));
    memset(can2, 0, sizeof(*can2));
    can1->TSR = CAN_TSR_TME0 | CAN_TSR_TME1 | CAN_TSR_TME2;
    can2->TSR = CAN_TSR_TME0 | CAN_TSR_TME1 | CAN_TSR_TME2;
}

static uint32_t make_std_rir(uint16_t std_id, uint8_t rtr)
{
    return ((uint32_t)std_id << CAN_TI0R_STID_Pos) | (rtr ? CAN_TI0R_RTR : 0U);
}

static uint32_t make_ext_rir(uint32_t ext_id, uint8_t rtr)
{
    return (ext_id << CAN_TI0R_EXID_Pos) | CAN_TI0R_IDE | (rtr ? CAN_TI0R_RTR : 0U);
}

static void push_rx0(CAN_TypeDef *can, uint32_t rir, uint8_t dlc, uint32_t dlr, uint32_t dhr,
                     uint8_t overrun)
{
    can->sFIFOMailBox[0].RIR = rir;
    can->sFIFOMailBox[0].RDTR = dlc;
    can->sFIFOMailBox[0].RDLR = dlr;
    can->sFIFOMailBox[0].RDHR = dhr;
    can->RF0R = 1U | (overrun ? CAN_RF0R_FOVR0 : 0U);
}

static uint32_t sim_tx_submit_if_requested(CAN_TypeDef *can, uint8_t mb_idx)
{
    static const uint32_t tme[3] = {CAN_TSR_TME0, CAN_TSR_TME1, CAN_TSR_TME2};
    uint32_t tir = can->sTxMailBox[mb_idx].TIR;
    if ((tir & CAN_TI0R_TXRQ) != 0U) {
        can->TSR &= ~tme[mb_idx];
        can->sTxMailBox[mb_idx].TIR = tir & ~CAN_TI0R_TXRQ;
        return 1U;
    }
    return 0U;
}

static void sim_tx_complete(CAN_TypeDef *can, uint8_t mb_idx, uint8_t ok)
{
    static const uint32_t tme[3] = {CAN_TSR_TME0, CAN_TSR_TME1, CAN_TSR_TME2};
    static const uint32_t rqcp[3] = {CAN_TSR_RQCP0, CAN_TSR_RQCP1, CAN_TSR_RQCP2};
    static const uint32_t txok[3] = {CAN_TSR_TXOK0, CAN_TSR_TXOK1, CAN_TSR_TXOK2};

    can->TSR |= tme[mb_idx] | rqcp[mb_idx] | (ok ? txok[mb_idx] : 0U);
}

static void test_1_init_sequence(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    assert(diag.magic == BRIDGE_DIAG_MAGIC);
    assert(diag.bitrate_bps == CAN_BITRATE_BPS);
    assert((can1.MCR & (CAN_MCR_TXFP | CAN_MCR_ABOM | CAN_MCR_DBF | CAN_MCR_INRQ)) ==
           (CAN_MCR_TXFP | CAN_MCR_ABOM | CAN_MCR_DBF));
    assert((can2.MCR & (CAN_MCR_TXFP | CAN_MCR_ABOM | CAN_MCR_DBF | CAN_MCR_INRQ)) ==
           (CAN_MCR_TXFP | CAN_MCR_ABOM | CAN_MCR_DBF));
    assert(can1.BTR == CAN_BTR_VALUE);
    assert(can2.BTR == CAN_BTR_VALUE);
    assert(can1.IER == (CAN_IER_FMPIE0 | CAN_IER_TMEIE));
    assert(can2.IER == (CAN_IER_FMPIE0 | CAN_IER_TMEIE));
    assert((can1.IER & (CAN_IER_ERRIE | CAN_IER_LECIE)) == 0U);
    assert(((can1.FMR & CAN_FMR_CAN2SB_Msk) >> CAN_FMR_CAN2SB_Pos) == 14U);
    assert((can1.FMR & CAN_FMR_FINIT) == 0U);
    assert((can1.FA1R & ((1UL << 0U) | (1UL << 14U))) == ((1UL << 0U) | (1UL << 14U)));
    assert((can1.FS1R & ((1UL << 0U) | (1UL << 14U))) == ((1UL << 0U) | (1UL << 14U)));
    assert(can1.sFilterRegister[0].FR1 == 0U && can1.sFilterRegister[0].FR2 == 0U);
    assert(can1.sFilterRegister[14].FR1 == 0U && can1.sFilterRegister[14].FR2 == 0U);
    assert(diag.port[0].waiting_sync == 0U && diag.port[1].waiting_sync == 0U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_1_init_sequence\n");
}

static void test_2_bidirectional_frame_preservation(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    const struct {
        uint8_t src;
        uint32_t rir;
        uint8_t dlc;
        uint32_t dlr;
        uint32_t dhr;
    } vecs[5] = {
        {0U, make_std_rir(0x201U, 0U), 8U, 0x11223344UL, 0x55667788UL},
        {0U, make_std_rir(0x305U, 1U), 0U, 0x00000000UL, 0x00000000UL},
        {1U, make_ext_rir(0x18FF50E5UL, 0U), 8U, 0xAABBCCDDUL, 0xEEFF0011UL},
        {1U, make_ext_rir(0x01234567UL, 1U), 3U, 0x00000000UL, 0x00000000UL},
        {0U, make_std_rir(0x7FFU, 0U), 0U, 0x00000000UL, 0x00000000UL},
    };

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    for (uint32_t i = 0U; i < 5U; i++) {
        CAN_TypeDef *src = (vecs[i].src == 0U) ? &can1 : &can2;
        CAN_TypeDef *dst = (vecs[i].src == 0U) ? &can2 : &can1;

        push_rx0(src, vecs[i].rir, vecs[i].dlc, vecs[i].dlr, vecs[i].dhr, 0U);
        bridge_on_rx0_isr(&ctx, vecs[i].src, 10U + i);
        assert((src->RF0R & CAN_RF0R_FMP0_Msk) == 0U);
        assert((g_last_rf0r_write & CAN_RF0R_RFOM0) != 0U);

        assert((dst->sTxMailBox[0].TIR & ~CAN_TI0R_TXRQ) == vecs[i].rir);
        assert((dst->sTxMailBox[0].TIR & CAN_TI0R_TXRQ) != 0U);
        assert(dst->sTxMailBox[0].TDTR == vecs[i].dlc);
        assert(dst->sTxMailBox[0].TDLR == vecs[i].dlr);
        assert(dst->sTxMailBox[0].TDHR == vecs[i].dhr);

        assert(sim_tx_submit_if_requested(dst, 0U) == 1U);
        sim_tx_complete(dst, 0U, 1U);
        bridge_on_tx_isr(&ctx, (uint8_t)(vecs[i].src ^ 1U), 10U + i);
        assert((dst->TSR & CAN_TSR_RQCP0) == 0U);
    }

    assert(diag.port[0].rx_frames == 3U && diag.port[1].tx_ok == 3U);
    assert(diag.port[1].rx_frames == 2U && diag.port[0].tx_ok == 2U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_2_bidirectional_frame_preservation\n");
}

static void test_3_fifo_burst_ordering(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    for (uint32_t i = 0U; i < 6U; i++) {
        push_rx0(&can1, make_std_rir((uint16_t)(0x100U + i), 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 20U);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }

    assert(ctx.port[1].tx_ring.count == 3U);
    assert(diag.port[1].tx_ring_high_water == 3U);

    for (uint32_t i = 0U; i < 3U; i++) {
        assert(can2.sTxMailBox[i].TDLR == i);
    }

    for (uint32_t i = 0U; i < 3U; i++) {
        sim_tx_complete(&can2, (uint8_t)i, 1U);
        bridge_on_tx_isr(&ctx, 1U, 21U);
        assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        assert(can2.sTxMailBox[i].TDLR == (3U + i));
    }

    for (uint32_t i = 0U; i < 3U; i++) {
        sim_tx_complete(&can2, (uint8_t)i, 1U);
        bridge_on_tx_isr(&ctx, 1U, 22U);
    }

    assert(ctx.port[1].tx_ring.count == 0U);
    assert(diag.port[1].tx_ok == 6U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_3_fifo_burst_ordering\n");
}

static void test_4_ring_overflow_evicts_oldest(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    for (uint32_t i = 0U; i < 70U; i++) {
        push_rx0(&can1, make_std_rir(0x400U, 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 50U);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }

    assert(ctx.port[1].tx_ring.count == BRIDGE_TX_RING_SIZE);
    assert(diag.port[1].tx_ring_high_water == BRIDGE_TX_RING_SIZE);
    assert(diag.port[1].tx_ring_overwrites == 3U);

    for (uint32_t i = 0U; i < 3U; i++) {
        sim_tx_complete(&can2, (uint8_t)i, 1U);
        bridge_on_tx_isr(&ctx, 1U, 51U);
        assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        /* Frames 0,1,2 went to HW mailboxes; 3,4,5 were overwritten; oldest remaining is 6. */
        assert(can2.sTxMailBox[i].TDLR == (6U + i));
    }

    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_4_ring_overflow_evicts_oldest\n");
}

static void test_5_can2_busoff_isolation_and_recovery(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    /* Fill CAN2 3 mailboxes + 2 frames in ring. */
    for (uint32_t i = 0U; i < 5U; i++) {
        push_rx0(&can1, make_std_rir(0x200U, 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 100U);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }
    assert(ctx.port[1].tx_ring.count == 2U);

    /* Enter Bus-Off on CAN2 only. */
    can2.ESR = CAN_ESR_BOFF | (248UL << CAN_ESR_TEC_Pos);
    bridge_housekeeping_1ms(&ctx, 101U);

    assert(diag.port[1].in_bus_off == 1U);
    assert(diag.port[1].bus_off_events == 1U);
    assert(diag.port[1].tx_aborted_busoff == 3U);
    assert(diag.port[1].tx_dropped_busoff == 2U);
    assert((can2.TSR & (CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2)) ==
           (CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2));
    assert(ctx.port[1].tx_ring.count == 0U);

    /* Complete aborts in hardware (TXOK=0). */
    can2.TSR &= ~(CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2);
    for (uint8_t k = 0U; k < 3U; k++) {
        sim_tx_complete(&can2, k, 0U);
    }
    bridge_on_tx_isr(&ctx, 1U, 102U);
    assert(diag.port[1].tx_err == 0U); /* Aborted frames must not inflate tx_err */

    /* New frame towards Bus-Off CAN2 is dropped immediately. */
    push_rx0(&can1, make_std_rir(0x201U, 0U), 4U, 99U, 0U, 0U);
    bridge_on_rx0_isr(&ctx, 0U, 103U);
    can1.RF0R = 0U;
    assert(diag.port[1].tx_dropped_busoff == 3U);

    /* Meanwhile CAN1 remains 100% healthy. */
    push_rx0(&can2, make_std_rir(0x501U, 0U), 4U, 0xCAFEU, 0U, 0U);
    bridge_on_rx0_isr(&ctx, 1U, 103U);
    can2.RF0R = 0U;
    assert(sim_tx_submit_if_requested(&can1, 0U) == 1U);
    sim_tx_complete(&can1, 0U, 1U);
    bridge_on_tx_isr(&ctx, 0U, 103U);
    assert(diag.port[0].tx_ok == 1U);
    assert(diag.port[0].in_bus_off == 0U);

    /* Bus-Off clears automatically via ABOM=1. */
    can2.ESR = 0U;
    bridge_housekeeping_1ms(&ctx, 105U);
    assert(diag.port[1].in_bus_off == 0U);
    assert(diag.port[1].bus_off_recoveries == 1U);

    push_rx0(&can1, make_std_rir(0x202U, 0U), 4U, 0x1234U, 0U, 0U);
    bridge_on_rx0_isr(&ctx, 0U, 106U);
    can1.RF0R = 0U;
    assert(sim_tx_submit_if_requested(&can2, 0U) == 1U);
    sim_tx_complete(&can2, 0U, 1U);
    bridge_on_tx_isr(&ctx, 1U, 106U);
    assert(diag.port[1].tx_ok == 1U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_5_can2_busoff_isolation_and_recovery\n");
}

static void test_6_no_ack_timeout_and_stale_eviction(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    can2.ESR = (128UL << CAN_ESR_TEC_Pos); /* Error-Passive, not Bus-Off */

    for (uint32_t i = 0U; i < 4U; i++) {
        push_rx0(&can1, make_std_rir((uint16_t)(0x300U + i), 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 200U);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }

    bridge_housekeeping_1ms(&ctx, 207U);
    assert(diag.port[1].tx_aborted_timeout == 0U);
    assert(diag.port[1].tx_dropped_stale == 0U);

    /* At 208 ms (8 ms elapsed): all 3 stuck mailboxes abort. */
    bridge_housekeeping_1ms(&ctx, 208U);
    assert(diag.port[1].tx_aborted_timeout == 3U);
    assert(diag.port[1].max_tec == 128U);
    assert((can2.TSR & (CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2)) ==
           (CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2));

    /* At 215 ms (15 ms elapsed): stale queued frame is evicted cleanly. */
    bridge_housekeeping_1ms(&ctx, 215U);
    assert(diag.port[1].tx_dropped_stale == 1U);
    assert(ctx.port[1].tx_ring.count == 0U);

    /* Hardware finishes the aborted mailboxes and TX ISR clears RQCP. */
    can2.TSR &= ~(CAN_TSR_ABRQ0 | CAN_TSR_ABRQ1 | CAN_TSR_ABRQ2);
    for (uint8_t k = 0U; k < 3U; k++) {
        sim_tx_complete(&can2, k, 0U);
    }
    bridge_on_tx_isr(&ctx, 1U, 215U);
    assert(diag.port[1].tx_err == 0U);

    /* Fresh frame forwards cleanly once ACK returns. */
    can2.ESR = 0U;
    push_rx0(&can1, make_std_rir(0x310U, 0U), 4U, 0xABCDU, 0U, 0U);
    bridge_on_rx0_isr(&ctx, 0U, 216U);
    can1.RF0R = 0U;
    assert(sim_tx_submit_if_requested(&can2, 0U) == 1U);
    sim_tx_complete(&can2, 0U, 1U);
    bridge_on_tx_isr(&ctx, 1U, 216U);
    assert(diag.port[1].tx_ok == 1U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_6_no_ack_timeout_and_stale_eviction\n");
}

static void test_7_boot_while_can2_shorted_dominant(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    can2.MSR = CAN_MSR_INAK; /* Shorted dominant holds bxCAN2 in INAK during init */

    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    assert(diag.port[0].waiting_sync == 0U);
    assert(diag.port[1].waiting_sync == 1U);

    /* Frames toward unsynced CAN2 are dropped; CAN1 works normally. */
    push_rx0(&can1, make_std_rir(0x111U, 0U), 2U, 0x1122U, 0U, 0U);
    bridge_on_rx0_isr(&ctx, 0U, 1U);
    can1.RF0R = 0U;
    assert(diag.port[1].tx_dropped_sync == 1U);

    /* Dominant short clears -> hardware exits INAK automatically. */
    can2.MSR = 0U;
    bridge_housekeeping_1ms(&ctx, 2U);
    assert(diag.port[1].waiting_sync == 0U);

    push_rx0(&can1, make_std_rir(0x112U, 0U), 2U, 0x3344U, 0U, 0U);
    bridge_on_rx0_isr(&ctx, 0U, 3U);
    can1.RF0R = 0U;
    assert(sim_tx_submit_if_requested(&can2, 0U) == 1U);
    sim_tx_complete(&can2, 0U, 1U);
    bridge_on_tx_isr(&ctx, 1U, 3U);
    assert(diag.port[1].tx_ok == 1U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_7_boot_while_can2_shorted_dominant\n");
}

static void test_8_rx_hw_overrun_accounting(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    push_rx0(&can2, make_std_rir(0x220U, 0U), 8U, 1U, 2U, 1U);
    bridge_on_rx0_isr(&ctx, 1U, 10U);
    assert(diag.port[1].rx_hw_overruns == 1U);
    assert((can2.RF0R & (CAN_RF0R_FMP0_Msk | CAN_RF0R_FOVR0)) == 0U);
    assert((g_last_rf0r_write & (CAN_RF0R_RFOM0 | CAN_RF0R_FOVR0)) ==
           (CAN_RF0R_RFOM0 | CAN_RF0R_FOVR0));
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_8_rx_hw_overrun_accounting\n");
}

static void test_9_tick_wraparound(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    for (uint32_t i = 0U; i < 4U; i++) {
        push_rx0(&can1, make_std_rir((uint16_t)(0x600U + i), 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 0xFFFFFFFCUL);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }

    /* 0x00000004 - 0xFFFFFFFC == 8 ms -> mailbox timeout */
    bridge_housekeeping_1ms(&ctx, 0x00000004UL);
    assert(diag.port[1].tx_aborted_timeout == 3U);

    /* 0x0000000B - 0xFFFFFFFC == 15 ms -> stale frame eviction */
    bridge_housekeeping_1ms(&ctx, 0x0000000BUL);
    assert(diag.port[1].tx_dropped_stale == 1U);
    assert(ctx.port[1].tx_ring.count == 0U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_9_tick_wraparound\n");
}

static void test_10_preemption_future_tick_not_expired(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    /* Simulate SysTick + CAN RX ISR advancing g_tick_ms to 101 after main captured 100. */
    for (uint32_t i = 0U; i < 4U; i++) {
        push_rx0(&can1, make_std_rir((uint16_t)(0x700U + i), 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 101U);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }

    bridge_housekeeping_1ms(&ctx, 100U);
    assert(diag.port[1].tx_aborted_timeout == 0U);
    assert(diag.port[1].tx_dropped_stale == 0U);
    assert(ctx.port[1].tx_ring.count == 1U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_10_preemption_future_tick_not_expired\n");
}

static void test_11_tx_isr_evicts_stale_before_submit(void)
{
    CAN_TypeDef can1, can2;
    struct bridge_diag diag;
    struct bridge_ctx ctx;

    reset_hw(&can1, &can2);
    bridge_init_state(&ctx, &can1, &can2, &diag);
    bridge_can_hw_init_pair(&ctx, CAN_BTR_VALUE, 8U);

    for (uint32_t i = 0U; i < 4U; i++) {
        push_rx0(&can1, make_std_rir((uint16_t)(0x710U + i), 0U), 4U, i, 0U, 0U);
        bridge_on_rx0_isr(&ctx, 0U, 100U);
        can1.RF0R = 0U;
        if (i < 3U) {
            assert(sim_tx_submit_if_requested(&can2, (uint8_t)i) == 1U);
        }
    }
    assert(ctx.port[1].tx_ring.count == 1U);

    /* At 115 ms, TX completion ISR must drop the 15 ms stale queued frame instead of submitting it. */
    sim_tx_complete(&can2, 0U, 1U);
    bridge_on_tx_isr(&ctx, 1U, 115U);
    assert(sim_tx_submit_if_requested(&can2, 0U) == 0U);
    assert(diag.port[1].tx_dropped_stale == 1U);
    assert(ctx.port[1].tx_ring.count == 0U);
    assert(g_irq_lock_depth == 0);
    printf("[PASS] test_11_tx_isr_evicts_stale_before_submit\n");
}

int main(void)
{
    test_1_init_sequence();
    test_2_bidirectional_frame_preservation();
    test_3_fifo_burst_ordering();
    test_4_ring_overflow_evicts_oldest();
    test_5_can2_busoff_isolation_and_recovery();
    test_6_no_ack_timeout_and_stale_eviction();
    test_7_boot_while_can2_shorted_dominant();
    test_8_rx_hw_overrun_accounting();
    test_9_tick_wraparound();
    test_10_preemption_future_tick_not_expired();
    test_11_tx_isr_evicts_stale_before_submit();
    printf("All 11 bridge_core unit tests PASSED.\n");
    return 0;
}
