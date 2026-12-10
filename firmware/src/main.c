#include <stdint.h>

#include "bridge_config.h"
#include "bridge_core.h"
#include "stm32f105xc.h"

extern uint32_t SystemCoreClock;

/* Non-static for direct live inspection via SWD/GDB (`print g_bridge_diag`). */
struct bridge_diag g_bridge_diag;
static struct bridge_ctx g_bridge;
static volatile uint32_t g_tick_ms;

static uint8_t wait_flag_set(volatile const uint32_t *reg, uint32_t mask, uint32_t loops)
{
    while (((*reg & mask) == 0U) && (loops > 0U)) {
        loops--;
    }
    return ((*reg & mask) != 0U) ? 1U : 0U;
}

static uint8_t wait_field_eq(volatile const uint32_t *reg, uint32_t mask, uint32_t val,
                             uint32_t loops)
{
    while (((*reg & mask) != val) && (loops > 0U)) {
        loops--;
    }
    return ((*reg & mask) == val) ? 1U : 0U;
}

static uint8_t wait_flag_clear(volatile const uint32_t *reg, uint32_t mask, uint32_t loops)
{
    while (((*reg & mask) != 0U) && (loops > 0U)) {
        loops--;
    }
    return ((*reg & mask) == 0U) ? 1U : 0U;
}

static void clock_init(void)
{
    RCC->CR |= RCC_CR_HSEON;
    if (wait_flag_set(&RCC->CR, RCC_CR_HSERDY, BRIDGE_INIT_WAIT_LOOPS) != 0U) {
        /* 2 wait states for 72 MHz (NOTE: 2 << Pos == 0x2; FLASH_ACR_LATENCY_2 in header is 0x4). */
        FLASH->ACR = FLASH_ACR_PRFTBE | (2UL << FLASH_ACR_LATENCY_Pos);

        /* 16 MHz HSE / 2 (PREDIV1) * 9 (PLL) = 72 MHz SYSCLK; APB1 = 36 MHz, APB2 = 72 MHz. */
        RCC->CFGR2 = (RCC->CFGR2 & ~(RCC_CFGR2_PREDIV1SRC_Msk | RCC_CFGR2_PREDIV1_Msk)) |
                     RCC_CFGR2_PREDIV1_DIV2;
        RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk |
                                   RCC_CFGR_PLLSRC_Msk | RCC_CFGR_PLLMULL_Msk)) |
                    RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1 |
                    RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9;

        RCC->CR |= RCC_CR_PLLON;
        if (wait_flag_set(&RCC->CR, RCC_CR_PLLRDY, BRIDGE_INIT_WAIT_LOOPS) != 0U) {
            RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | RCC_CFGR_SW_PLL;
            if (wait_field_eq(&RCC->CFGR, RCC_CFGR_SWS_Msk, RCC_CFGR_SWS_PLL,
                              BRIDGE_INIT_WAIT_LOOPS) != 0U) {
                SystemCoreClock = 72000000UL;
                g_bridge_diag.clock_source = BRIDGE_CLK_HSE_72MHZ;
                return;
            }
        }
    }

    /* Ensure SYSCLK is back on HSI and PLL is fully disabled before reconfiguring PLLSRC/PLLMULL. */
    RCC->CFGR &= ~RCC_CFGR_SW_Msk;
    if ((wait_field_eq(&RCC->CFGR, RCC_CFGR_SWS_Msk, RCC_CFGR_SWS_HSI, BRIDGE_INIT_WAIT_LOOPS) != 0U) &&
        ((RCC->CR &= ~RCC_CR_PLLON),
         (wait_flag_clear(&RCC->CR, RCC_CR_PLLRDY, BRIDGE_INIT_WAIT_LOOPS) != 0U))) {
        /* Fallback for crystal-less bench debugging: HSI/2 (4 MHz) * 9 = 36 MHz SYSCLK, PCLK1 = 36 MHz. */
        FLASH->ACR = FLASH_ACR_PRFTBE | (1UL << FLASH_ACR_LATENCY_Pos);
        RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk |
                                   RCC_CFGR_PLLSRC_Msk | RCC_CFGR_PLLMULL_Msk)) |
                    RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV1 | RCC_CFGR_PPRE2_DIV1 |
                    RCC_CFGR_PLLMULL9;

        RCC->CR |= RCC_CR_PLLON;
        if ((wait_flag_set(&RCC->CR, RCC_CR_PLLRDY, BRIDGE_INIT_WAIT_LOOPS) != 0U) &&
            ((RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | RCC_CFGR_SW_PLL),
             wait_field_eq(&RCC->CFGR, RCC_CFGR_SWS_Msk, RCC_CFGR_SWS_PLL,
                           BRIDGE_INIT_WAIT_LOOPS) != 0U)) {
            SystemCoreClock = 36000000UL;
            g_bridge_diag.clock_source = BRIDGE_CLK_HSI_36MHZ_FALLBACK;
            return;
        }
    }

    RCC->CFGR &= ~RCC_CFGR_SW_Msk;
    FLASH->ACR = FLASH_ACR_PRFTBE;
    SystemCoreClock = 8000000UL;
    g_bridge_diag.clock_source = BRIDGE_CLK_HSI_FAIL;
}

static void gpio_init(void)
{
    volatile uint32_t dummy;

    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN |
                    RCC_APB2ENR_IOPCEN | RCC_APB2ENR_IOPDEN;
    dummy = RCC->APB2ENR;
    (void)dummy;

    /* Put unused pins into Analog Input (0x0) to minimize leakage and noise pickup. */
    GPIOA->CRL = 0x00000000UL;
    GPIOA->CRH &= (0xFUL << 20U) | (0xFUL << 24U); /* Keep PA13 (SWDIO) and PA14 (SWCLK) */
    GPIOB->CRL = 0x00000000UL;
    /* PC0 (LED_SYS), PC1 (LED_CAN1), PC2 (LED_CAN2): 2 MHz Push-Pull Output (0x2); PC3..7 Analog. */
    GPIOC->BRR = (1UL << BRIDGE_LED_SYS_PIN) | (1UL << BRIDGE_LED_CAN1_PIN) |
                 (1UL << BRIDGE_LED_CAN2_PIN);
    GPIOC->CRL = (0x2UL << (BRIDGE_LED_SYS_PIN * 4U)) | (0x2UL << (BRIDGE_LED_CAN1_PIN * 4U)) |
                 (0x2UL << (BRIDGE_LED_CAN2_PIN * 4U));
    GPIOC->CRH = 0x00000000UL;
    GPIOD->CRL &= (0xFUL << 0U) | (0xFUL << 4U); /* Keep PD0/PD1 (16 MHz HSE) */
    GPIOD->CRH = 0x00000000UL;

    /*
     * Always explicitly write SWJ_CFG = JTAGDISABLE because SWJ_CFG is write-only in AFIO->MAPR.
     * CAN1 -> Remap1 (PB8 RX, PB9 TX); CAN2 -> Default (PB12 RX, PB13 TX).
     */
    AFIO->MAPR = (AFIO->MAPR & ~(AFIO_MAPR_SWJ_CFG_Msk | AFIO_MAPR_CAN_REMAP_Msk |
                                 AFIO_MAPR_CAN2_REMAP_Msk)) |
                 AFIO_MAPR_SWJ_CFG_JTAGDISABLE | AFIO_MAPR_CAN_REMAP_REMAP2;

    /* Pull-up on CAN RX pins avoids floating recessive glitches during transceiver power-up. */
    GPIOB->BSRR = (1UL << 8U) | (1UL << 12U);
    GPIOB->CRH = (0x8UL << 0U) |  /* PB8:  CAN1_RX Input Pull-Up */
                 (0xBUL << 4U) |  /* PB9:  CAN1_TX AF Push-Pull 50 MHz */
                 (0x8UL << 16U) | /* PB12: CAN2_RX Input Pull-Up */
                 (0xBUL << 20U);  /* PB13: CAN2_TX AF Push-Pull 50 MHz */
}

static void iwdg_init(void)
{
#if BRIDGE_IWDG_ENABLE
    uint32_t loops = BRIDGE_INIT_WAIT_LOOPS;

    IWDG->KR = 0x5555U;
    IWDG->PR = BRIDGE_IWDG_PR_DIV32;
    IWDG->RLR = BRIDGE_IWDG_RLR_VAL;
    while (((IWDG->SR & (IWDG_SR_PVU | IWDG_SR_RVU)) != 0U) && (loops > 0U)) {
        loops--;
    }
    IWDG->KR = 0xAAAAU;
    IWDG->KR = 0xCCCCU;
#endif
}

static inline void iwdg_kick(void)
{
#if BRIDGE_IWDG_ENABLE
    IWDG->KR = 0xAAAAU;
#endif
}

void SysTick_Handler(void)
{
    g_tick_ms++;
}

void CAN1_RX0_IRQHandler(void)
{
    bridge_on_rx0_isr(&g_bridge, 0U, g_tick_ms);
}

void CAN1_TX_IRQHandler(void)
{
    bridge_on_tx_isr(&g_bridge, 0U, g_tick_ms);
}

void CAN2_RX0_IRQHandler(void)
{
    bridge_on_rx0_isr(&g_bridge, 1U, g_tick_ms);
}

void CAN2_TX_IRQHandler(void)
{
    bridge_on_tx_isr(&g_bridge, 1U, g_tick_ms);
}

static void set_pc_led(uint8_t pin, uint8_t on)
{
    if (on != 0U) {
        GPIOC->BSRR = (1UL << pin);
    } else {
        GPIOC->BRR = (1UL << pin);
    }
}

static void update_status_leds_1ms(uint32_t now_ms, uint8_t can_enabled)
{
    static uint32_t last_total[2];
    static uint16_t act_hold_ms[2];
    static const uint8_t k_can_led_pin[2] = {BRIDGE_LED_CAN1_PIN, BRIDGE_LED_CAN2_PIN};

    uint32_t sys_period = (g_bridge_diag.clock_source == BRIDGE_CLK_HSE_72MHZ)
                              ? (2U * BRIDGE_LED_SYS_HALF_PERIOD_MS)
                              : (2U * BRIDGE_LED_FAIL_HALF_PERIOD_MS);
    uint8_t sys_on = ((now_ms % sys_period) < (sys_period / 2U)) ? 1U : 0U;
    set_pc_led(BRIDGE_LED_SYS_PIN, sys_on);

    for (uint8_t i = 0U; i < 2U; i++) {
        const struct bridge_port_stats *st = &g_bridge_diag.port[i];
        uint32_t total = st->rx_frames + st->tx_ok;
        uint8_t fault = (can_enabled == 0U) || (st->in_bus_off != 0U) || (st->waiting_sync != 0U) ||
                        ((st->last_esr & CAN_ESR_EPVF) != 0U);
        uint8_t led_on = 0U;

        if (total != last_total[i]) {
            last_total[i] = total;
            act_hold_ms[i] = BRIDGE_LED_CAN_ACT_HOLD_MS;
        } else if (act_hold_ms[i] > 0U) {
            act_hold_ms[i]--;
        }

        if (fault != 0U) {
            led_on = 1U;
        } else if (act_hold_ms[i] > 0U) {
            led_on = ((now_ms % (2U * BRIDGE_LED_CAN_ACT_HALF_MS)) < BRIDGE_LED_CAN_ACT_HALF_MS)
                         ? 1U
                         : 0U;
        }

        set_pc_led(k_can_led_pin[i], led_on);
    }
}

int main(void)
{
    uint32_t reset_flags = RCC->CSR;
    uint32_t last_tick_ms = 0U;
    uint8_t can_enabled;

    RCC->CSR |= RCC_CSR_RMVF;
    DBGMCU->CR |= DBGMCU_CR_DBG_IWDG_STOP;

    bridge_init_state(&g_bridge, CAN1, CAN2, &g_bridge_diag);
    g_bridge_diag.reset_flags = reset_flags;

    clock_init();
    NVIC_SetPriorityGrouping(3U);
    (void)SysTick_Config(SystemCoreClock / 1000UL);
    NVIC_SetPriority(SysTick_IRQn, BRIDGE_SYSTICK_IRQ_PRIO);

    gpio_init();

    can_enabled =
        ((g_bridge_diag.clock_source == BRIDGE_CLK_HSE_72MHZ) ||
         ((BRIDGE_REQUIRE_HSE_LOCK == 0) &&
          (g_bridge_diag.clock_source == BRIDGE_CLK_HSI_36MHZ_FALLBACK)))
            ? 1U
            : 0U;

    if (can_enabled != 0U) {
        RCC->APB1ENR |= RCC_APB1ENR_CAN1EN | RCC_APB1ENR_CAN2EN;
        RCC->APB1RSTR |= RCC_APB1RSTR_CAN1RST | RCC_APB1RSTR_CAN2RST;
        RCC->APB1RSTR &= ~(RCC_APB1RSTR_CAN1RST | RCC_APB1RSTR_CAN2RST);

        bridge_can_hw_init_pair(&g_bridge, CAN_BTR_VALUE, BRIDGE_INIT_WAIT_LOOPS);

        NVIC_SetPriority(CAN1_RX0_IRQn, BRIDGE_CAN1_IRQ_PRIO);
        NVIC_SetPriority(CAN1_TX_IRQn, BRIDGE_CAN1_IRQ_PRIO);
        NVIC_SetPriority(CAN2_RX0_IRQn, BRIDGE_CAN2_IRQ_PRIO);
        NVIC_SetPriority(CAN2_TX_IRQn, BRIDGE_CAN2_IRQ_PRIO);

        NVIC_EnableIRQ(CAN1_RX0_IRQn);
        NVIC_EnableIRQ(CAN1_TX_IRQn);
        NVIC_EnableIRQ(CAN2_RX0_IRQn);
        NVIC_EnableIRQ(CAN2_TX_IRQn);
    }

    iwdg_init();

    for (;;) {
        uint32_t now_ms = g_tick_ms;
        if (now_ms != last_tick_ms) {
            last_tick_ms = now_ms;
            if (can_enabled != 0U) {
                bridge_housekeeping_1ms(&g_bridge, now_ms);
            } else {
                g_bridge_diag.uptime_ms = now_ms;
            }
            update_status_leds_1ms(now_ms, can_enabled);
            iwdg_kick();
        }
        __WFI();
    }
}
