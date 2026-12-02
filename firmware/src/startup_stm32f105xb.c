#include <stddef.h>
#include <stdint.h>

#include "stm32f105xc.h"

uint32_t SystemCoreClock = 72000000UL;

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main(void);

void SystemInit(void)
{
    /* Clock and Flash wait states are configured explicitly in main(). */
}

/* Minimal freestanding memory primitives for -nostdlib builds. */
void *memset(void *dst, int val, size_t len)
{
    uint8_t *p = (uint8_t *)dst;
    uint8_t byte = (uint8_t)val;

    for (size_t i = 0U; i < len; i++) {
        p[i] = byte;
    }

    return dst;
}

void *memcpy(void *dst, const void *src, size_t len)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    for (size_t i = 0U; i < len; i++) {
        d[i] = s[i];
    }

    return dst;
}

void Default_Handler(void)
{
    for (;;) {
        __NOP();
    }
}

void __attribute__((noreturn)) Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {
        *dst++ = *src++;
    }

    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0U;
    }

    SystemInit();
    (void)main();

    for (;;) {
        __NOP();
    }
}

/* Core exception weak aliases */
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* STM32F105 external IRQ weak aliases */
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TAMPER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1_2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

const uintptr_t g_pfnVectors[16U + 68U] __attribute__((section(".isr_vector"), used)) = {
    (uintptr_t)&_estack,
    (uintptr_t)Reset_Handler,
    (uintptr_t)NMI_Handler,
    (uintptr_t)HardFault_Handler,
    (uintptr_t)MemManage_Handler,
    (uintptr_t)BusFault_Handler,
    (uintptr_t)UsageFault_Handler,
    0U,
    0U,
    0U,
    0U,
    (uintptr_t)SVC_Handler,
    (uintptr_t)DebugMon_Handler,
    0U,
    (uintptr_t)PendSV_Handler,
    (uintptr_t)SysTick_Handler,

    /* External Interrupts (IRQ 0 .. 42) */
    (uintptr_t)WWDG_IRQHandler,         /* 0  */
    (uintptr_t)PVD_IRQHandler,          /* 1  */
    (uintptr_t)TAMPER_IRQHandler,       /* 2  */
    (uintptr_t)RTC_IRQHandler,          /* 3  */
    (uintptr_t)FLASH_IRQHandler,        /* 4  */
    (uintptr_t)RCC_IRQHandler,          /* 5  */
    (uintptr_t)EXTI0_IRQHandler,        /* 6  */
    (uintptr_t)EXTI1_IRQHandler,        /* 7  */
    (uintptr_t)EXTI2_IRQHandler,        /* 8  */
    (uintptr_t)EXTI3_IRQHandler,        /* 9  */
    (uintptr_t)EXTI4_IRQHandler,        /* 10 */
    (uintptr_t)DMA1_Channel1_IRQHandler,/* 11 */
    (uintptr_t)DMA1_Channel2_IRQHandler,/* 12 */
    (uintptr_t)DMA1_Channel3_IRQHandler,/* 13 */
    (uintptr_t)DMA1_Channel4_IRQHandler,/* 14 */
    (uintptr_t)DMA1_Channel5_IRQHandler,/* 15 */
    (uintptr_t)DMA1_Channel6_IRQHandler,/* 16 */
    (uintptr_t)DMA1_Channel7_IRQHandler,/* 17 */
    (uintptr_t)ADC1_2_IRQHandler,       /* 18 */
    (uintptr_t)CAN1_TX_IRQHandler,      /* 19 */
    (uintptr_t)CAN1_RX0_IRQHandler,     /* 20 */
    (uintptr_t)CAN1_RX1_IRQHandler,     /* 21 */
    (uintptr_t)CAN1_SCE_IRQHandler,     /* 22 */
    (uintptr_t)EXTI9_5_IRQHandler,      /* 23 */
    (uintptr_t)TIM1_BRK_IRQHandler,     /* 24 */
    (uintptr_t)TIM1_UP_IRQHandler,      /* 25 */
    (uintptr_t)TIM1_TRG_COM_IRQHandler, /* 26 */
    (uintptr_t)TIM1_CC_IRQHandler,      /* 27 */
    (uintptr_t)TIM2_IRQHandler,         /* 28 */
    (uintptr_t)TIM3_IRQHandler,         /* 29 */
    (uintptr_t)TIM4_IRQHandler,         /* 30 */
    (uintptr_t)I2C1_EV_IRQHandler,      /* 31 */
    (uintptr_t)I2C1_ER_IRQHandler,      /* 32 */
    (uintptr_t)I2C2_EV_IRQHandler,      /* 33 */
    (uintptr_t)I2C2_ER_IRQHandler,      /* 34 */
    (uintptr_t)SPI1_IRQHandler,         /* 35 */
    (uintptr_t)SPI2_IRQHandler,         /* 36 */
    (uintptr_t)USART1_IRQHandler,       /* 37 */
    (uintptr_t)USART2_IRQHandler,       /* 38 */
    (uintptr_t)USART3_IRQHandler,       /* 39 */
    (uintptr_t)EXTI15_10_IRQHandler,    /* 40 */
    (uintptr_t)RTC_Alarm_IRQHandler,    /* 41 */
    (uintptr_t)OTG_FS_WKUP_IRQHandler,  /* 42 */

    /* Reserved (IRQ 43 .. 49) */
    0U, 0U, 0U, 0U, 0U, 0U, 0U,

    /* External Interrupts (IRQ 50 .. 60) */
    (uintptr_t)TIM5_IRQHandler,         /* 50 */
    (uintptr_t)SPI3_IRQHandler,         /* 51 */
    (uintptr_t)UART4_IRQHandler,        /* 52 */
    (uintptr_t)UART5_IRQHandler,        /* 53 */
    (uintptr_t)TIM6_IRQHandler,         /* 54 */
    (uintptr_t)TIM7_IRQHandler,         /* 55 */
    (uintptr_t)DMA2_Channel1_IRQHandler,/* 56 */
    (uintptr_t)DMA2_Channel2_IRQHandler,/* 57 */
    (uintptr_t)DMA2_Channel3_IRQHandler,/* 58 */
    (uintptr_t)DMA2_Channel4_IRQHandler,/* 59 */
    (uintptr_t)DMA2_Channel5_IRQHandler,/* 60 */

    /* Reserved (IRQ 61 .. 62) */
    0U, 0U,

    /* External Interrupts (IRQ 63 .. 67) */
    (uintptr_t)CAN2_TX_IRQHandler,      /* 63 */
    (uintptr_t)CAN2_RX0_IRQHandler,     /* 64 */
    (uintptr_t)CAN2_RX1_IRQHandler,     /* 65 */
    (uintptr_t)CAN2_SCE_IRQHandler,     /* 66 */
    (uintptr_t)OTG_FS_IRQHandler        /* 67 */
};

_Static_assert(CAN1_TX_IRQn == 19, "CAN1_TX_IRQn mismatch");
_Static_assert(CAN1_RX0_IRQn == 20, "CAN1_RX0_IRQn mismatch");
_Static_assert(CAN2_TX_IRQn == 63, "CAN2_TX_IRQn mismatch");
_Static_assert(CAN2_RX0_IRQn == 64, "CAN2_RX0_IRQn mismatch");
_Static_assert(sizeof(g_pfnVectors) == 84U * sizeof(uintptr_t), "Vector table size mismatch");
