#ifndef BRIDGE_CONFIG_H
#define BRIDGE_CONFIG_H

#include <stdint.h>

/* Default Classic CAN bitrate: 1 Mbps (override via -DCAN_BITRATE_BPS=...) */
#ifndef CAN_BITRATE_BPS
#define CAN_BITRATE_BPS 1000000UL
#endif

/*
 * PCLK1 is 36 MHz in both 72 MHz HSE PLL mode and 36 MHz HSI fallback mode.
 * Bit timing uses 18 tq/bit:
 *   SYNC_SEG = 1 tq
 *   TS1      = 14 tq (register field = 13)
 *   TS2      = 3 tq  (register field = 2)
 *   SJW      = 2 tq  (register field = 1)
 * Sample point = (1 + 14) / 18 = 83.33%.
 */
#if CAN_BITRATE_BPS == 1000000UL
#define CAN_BTR_BRP_VAL 1U /* Prescaler = 2 */
#elif CAN_BITRATE_BPS == 500000UL
#define CAN_BTR_BRP_VAL 3U /* Prescaler = 4 */
#elif CAN_BITRATE_BPS == 250000UL
#define CAN_BTR_BRP_VAL 7U /* Prescaler = 8 */
#else
#error "Unsupported CAN_BITRATE_BPS (supported: 1000000UL, 500000UL, 250000UL)"
#endif

#define CAN_BTR_SJW_VAL 1U
#define CAN_BTR_TS1_VAL 13U
#define CAN_BTR_TS2_VAL 2U

#define CAN_BTR_VALUE                                                                 \
    (((uint32_t)CAN_BTR_SJW_VAL << 24U) | ((uint32_t)CAN_BTR_TS2_VAL << 20U) |        \
     ((uint32_t)CAN_BTR_TS1_VAL << 16U) | ((uint32_t)CAN_BTR_BRP_VAL))

/* Software TX FIFO capacity per CAN port (must be a power of 2). */
#define BRIDGE_TX_RING_SIZE 64U
_Static_assert((BRIDGE_TX_RING_SIZE & (BRIDGE_TX_RING_SIZE - 1U)) == 0U,
               "BRIDGE_TX_RING_SIZE must be a power of 2");

/* Fault isolation and stale-frame timeouts (ms). */
#define BRIDGE_TX_MAILBOX_TIMEOUT_MS 8U
#define BRIDGE_TX_FRAME_MAX_AGE_MS   15U

/* Bounded wait loop limit (~10 ms) for clock/bxCAN mode transitions. */
#define BRIDGE_INIT_WAIT_LOOPS 200000U

/* Independent watchdog (~400 ms nominal: 40 kHz LSI / 32 = 1.25 kHz, RLR = 500). */
#ifndef BRIDGE_IWDG_ENABLE
#define BRIDGE_IWDG_ENABLE 1
#endif
#define BRIDGE_IWDG_PR_DIV32 3U
#define BRIDGE_IWDG_RLR_VAL  500U

/* NVIC priorities (4 preemption bits, 0 subpriority bits via PriorityGrouping(3)). */
#define BRIDGE_CAN1_IRQ_PRIO    1U /* Protected inner side (Referee Trunk / Speed Sensor) */
#define BRIDGE_CAN2_IRQ_PRIO    2U /* Exposed 8-pin branch side */
#define BRIDGE_SYSTICK_IRQ_PRIO 3U

/*
 * Require verified 16 MHz HSE + PLL lock before enabling CAN transceivers/controllers.
 * Set to 0 only for crystal-less bench debugging with HSI fallback.
 */
#ifndef BRIDGE_REQUIRE_HSE_LOCK
#define BRIDGE_REQUIRE_HSE_LOCK 1
#endif

/* Status LED pins on GPIOC (unused/NC on legacy Host & Module boards, safe to drive). */
#define BRIDGE_LED_SYS_PIN  0U /* PC0: Blue — 1 Hz HSE OK, 10 Hz HSE fault */
#define BRIDGE_LED_CAN1_PIN 1U /* PC1: Green — Safe side CAN1 (OFF=idle, blink=active, ON=fault) */
#define BRIDGE_LED_CAN2_PIN 2U /* PC2: Red — Exposed side CAN2 (OFF=idle, blink=active, ON=fault) */

#define BRIDGE_LED_SYS_HALF_PERIOD_MS  500U
#define BRIDGE_LED_FAIL_HALF_PERIOD_MS 50U
#define BRIDGE_LED_CAN_ACT_HALF_MS     50U
#define BRIDGE_LED_CAN_ACT_HOLD_MS     120U

/* Live SWD diagnostics identifiers. */
#define BRIDGE_DIAG_MAGIC             0x524D3237UL /* "RM27" */
#define BRIDGE_FW_VERSION             0x00010100UL /* v1.1.0 */
#define BRIDGE_CLK_HSE_72MHZ          1U
#define BRIDGE_CLK_HSI_36MHZ_FALLBACK 2U
#define BRIDGE_CLK_HSI_FAIL           3U

#endif /* BRIDGE_CONFIG_H */
