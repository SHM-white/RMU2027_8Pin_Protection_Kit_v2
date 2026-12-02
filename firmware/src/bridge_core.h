#ifndef BRIDGE_CORE_H
#define BRIDGE_CORE_H

#include <stdint.h>

#include "bridge_config.h"

#ifdef BRIDGE_UNIT_TEST
#include "test_can_regs.h"
uint32_t bridge_irq_lock(void);
void bridge_irq_unlock(uint32_t primask);
void bxcan_write_tsr_rcw1(CAN_TypeDef *can, uint32_t val);
void bxcan_write_tsr_abrq(CAN_TypeDef *can, uint32_t val);
void bxcan_write_rf0r_rcw1(CAN_TypeDef *can, uint32_t val);
#else
#include "stm32f105xc.h"
static inline uint32_t bridge_irq_lock(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static inline void bridge_irq_unlock(uint32_t primask)
{
    __set_PRIMASK(primask);
}

static inline void bxcan_write_tsr_rcw1(CAN_TypeDef *can, uint32_t val)
{
    can->TSR = val;
}

static inline void bxcan_write_tsr_abrq(CAN_TypeDef *can, uint32_t val)
{
    can->TSR = val;
}

static inline void bxcan_write_rf0r_rcw1(CAN_TypeDef *can, uint32_t val)
{
    can->RF0R = val;
}
#endif

struct can_raw_frame {
    uint32_t tir;        /* RIR & ~CAN_TI0R_TXRQ: preserves STID, EXID, IDE, RTR */
    uint32_t dlr;        /* Low 4 payload bytes */
    uint32_t dhr;        /* High 4 payload bytes */
    uint32_t rx_tick_ms; /* Arrival timestamp for stale-frame eviction */
    uint8_t dlc;         /* 0..8 */
};

struct can_tx_ring {
    struct can_raw_frame frames[BRIDGE_TX_RING_SIZE];
    uint16_t head;
    uint16_t tail;
    uint16_t count;
};

struct bridge_port_stats {
    uint32_t rx_frames;
    uint32_t rx_hw_overruns;
    uint32_t tx_ok;
    uint32_t tx_err;
    uint32_t tx_aborted_timeout;
    uint32_t tx_aborted_busoff;
    uint32_t tx_dropped_busoff;
    uint32_t tx_dropped_sync;
    uint32_t tx_dropped_stale;
    uint32_t tx_ring_overwrites;
    uint32_t tx_ring_high_water;
    uint32_t bus_off_events;
    uint32_t bus_off_recoveries;
    uint32_t last_esr;
    uint8_t max_tec;
    uint8_t max_rec;
    uint8_t in_bus_off;
    uint8_t waiting_sync;
};

struct bridge_diag {
    uint32_t magic;
    uint32_t version;
    uint32_t bitrate_bps;
    uint32_t clock_source;
    uint32_t reset_flags;
    volatile uint32_t uptime_ms;
    struct bridge_port_stats port[2];
};

struct bridge_port {
    CAN_TypeDef *can;
    struct can_tx_ring tx_ring;
    uint32_t mb_submit_ms[3];
    uint8_t mb_in_use[3];
    uint8_t mb_aborting[3];
    struct bridge_port_stats *stats;
};

struct bridge_ctx {
    struct bridge_port port[2];
    struct bridge_diag *diag;
};

void bridge_init_state(struct bridge_ctx *ctx, CAN_TypeDef *can1, CAN_TypeDef *can2,
                       struct bridge_diag *diag);

void bridge_can_hw_init_pair(struct bridge_ctx *ctx, uint32_t btr_val, uint32_t timeout_loops);

void bridge_on_rx0_isr(struct bridge_ctx *ctx, uint8_t src_idx, uint32_t now_ms);

void bridge_on_tx_isr(struct bridge_ctx *ctx, uint8_t port_idx, uint32_t now_ms);

void bridge_enqueue_and_kick(struct bridge_port *dst, const struct can_raw_frame *frame,
                             uint32_t now_ms);

void bridge_housekeeping_1ms(struct bridge_ctx *ctx, uint32_t now_ms);

#endif /* BRIDGE_CORE_H */
