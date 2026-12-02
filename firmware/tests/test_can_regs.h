#ifndef TEST_CAN_REGS_H
#define TEST_CAN_REGS_H

#include <stdint.h>

#ifndef __IO
#define __IO volatile
#endif

typedef struct {
    __IO uint32_t TIR;
    __IO uint32_t TDTR;
    __IO uint32_t TDLR;
    __IO uint32_t TDHR;
} CAN_TxMailBox_TypeDef;

typedef struct {
    __IO uint32_t RIR;
    __IO uint32_t RDTR;
    __IO uint32_t RDLR;
    __IO uint32_t RDHR;
} CAN_FIFOMailBox_TypeDef;

typedef struct {
    __IO uint32_t FR1;
    __IO uint32_t FR2;
} CAN_FilterRegister_TypeDef;

typedef struct {
    __IO uint32_t MCR;
    __IO uint32_t MSR;
    __IO uint32_t TSR;
    __IO uint32_t RF0R;
    __IO uint32_t RF1R;
    __IO uint32_t IER;
    __IO uint32_t ESR;
    __IO uint32_t BTR;
    uint32_t RESERVED0[88];
    CAN_TxMailBox_TypeDef sTxMailBox[3];
    CAN_FIFOMailBox_TypeDef sFIFOMailBox[2];
    uint32_t RESERVED1[12];
    __IO uint32_t FMR;
    __IO uint32_t FM1R;
    uint32_t RESERVED2;
    __IO uint32_t FS1R;
    uint32_t RESERVED3;
    __IO uint32_t FFA1R;
    uint32_t RESERVED4;
    __IO uint32_t FA1R;
    uint32_t RESERVED5[8];
    CAN_FilterRegister_TypeDef sFilterRegister[28];
} CAN_TypeDef;

#define CAN_MCR_INRQ  (1U << 0U)
#define CAN_MCR_SLEEP (1U << 1U)
#define CAN_MCR_TXFP  (1U << 2U)
#define CAN_MCR_ABOM  (1U << 6U)
#define CAN_MCR_DBF   (1U << 16U)

#define CAN_MSR_INAK (1U << 0U)
#define CAN_MSR_SLAK (1U << 1U)

#define CAN_TSR_RQCP0 (1U << 0U)
#define CAN_TSR_TXOK0 (1U << 1U)
#define CAN_TSR_ABRQ0 (1U << 7U)
#define CAN_TSR_RQCP1 (1U << 8U)
#define CAN_TSR_TXOK1 (1U << 9U)
#define CAN_TSR_ABRQ1 (1U << 15U)
#define CAN_TSR_RQCP2 (1U << 16U)
#define CAN_TSR_TXOK2 (1U << 17U)
#define CAN_TSR_ABRQ2 (1U << 23U)
#define CAN_TSR_TME0  (1U << 26U)
#define CAN_TSR_TME1  (1U << 27U)
#define CAN_TSR_TME2  (1U << 28U)

#define CAN_RF0R_FMP0_Msk (0x3U << 0U)
#define CAN_RF0R_FULL0    (1U << 3U)
#define CAN_RF0R_FOVR0    (1U << 4U)
#define CAN_RF0R_RFOM0    (1U << 5U)

#define CAN_IER_TMEIE  (1U << 0U)
#define CAN_IER_FMPIE0 (1U << 1U)
#define CAN_IER_ERRIE  (1U << 15U)
#define CAN_IER_LECIE  (1U << 11U)

#define CAN_ESR_BOFF    (1U << 2U)
#define CAN_ESR_TEC_Pos (16U)
#define CAN_ESR_TEC_Msk (0xFFU << CAN_ESR_TEC_Pos)
#define CAN_ESR_REC_Pos (24U)
#define CAN_ESR_REC_Msk (0xFFU << CAN_ESR_REC_Pos)

#define CAN_TI0R_TXRQ     (1U << 0U)
#define CAN_TI0R_RTR      (1U << 1U)
#define CAN_TI0R_IDE      (1U << 2U)
#define CAN_TI0R_EXID_Pos (3U)
#define CAN_TI0R_STID_Pos (21U)

#define CAN_RDT0R_DLC_Msk (0xFU << 0U)

#define CAN_FMR_FINIT      (1U << 0U)
#define CAN_FMR_CAN2SB_Pos (8U)
#define CAN_FMR_CAN2SB_Msk (0x3FU << CAN_FMR_CAN2SB_Pos)

#endif /* TEST_CAN_REGS_H */
