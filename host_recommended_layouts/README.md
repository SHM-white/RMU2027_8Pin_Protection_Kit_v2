# Host Board (`PCB1`) 主要芯片官方推荐 Layout 图集

本目录整理了 **Host Board（车体侧隔离保护板）** 全部核心芯片与关键接口的**原厂数据手册 / 官方 EVM PCB 推荐布局截图**（均以 300 DPI 高清裁剪自原厂 PDF），方便在立创 EDA 绘制 `PCB1` 4 层板时直接对照参考。

---

## 图集索引与 `PCB1` 核心画板要点

| 序号 | 位号 | 芯片型号（封装） | 推荐 Layout 截图文件 | 原厂来源 | `PCB1` 必看关键要点 |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | **`U1`** | `URB2412YMD-20WR3`（6 脚直插 25.4×25.4 mm） | [01_U1_URB2412YMD-20WR3_Recommended_Layout_and_Pinout.png](01_U1_URB2412YMD-20WR3_Recommended_Layout_and_Pinout.png) | Mornsun `URB_YMD-20WR3` p.6 | 跨接 `GND_MAIN` 与 `GND_REF_ISO` 隔离带；**正下方全层挖空 ≥ 2.5–4.0 mm 禁布区**；`C1(100µF/50V)` 紧贴 `Pin 2/3`，`C2(100µF/25V) + C_ISO1(47µF)` 紧贴 `Pin 4/6` |
| 2a | **`U2`** | `TPS26600RHFR`（VQFN-24，12 V 隔离 eFuse） | [02a_U2_TPS26600RHFR_VQFN24_Layout_Example.png](02a_U2_TPS26600RHFR_VQFN24_Layout_Example.png) | TI `SLVSDG2G` p.41 Fig.72 | **严禁短接 `RTN_HOST` 与 `GND_REF_ISO`！** 底部 `PowerPad`、`Pin 15(RTN)`、`R_H3`/`R_ILIM_H`/`C_dVdT_H`/`MODE` 全部归独立 `RTN_HOST` 铜皮孤岛（打散热过孔至独立内层/底层 `RTN_HOST` 铜皮）；`Pin 17(GND)` 单线回 `GND_REF_ISO` 功率地 |
| 2b | **`U2`** | `TPS26600-02EVM` 实板参考 | [02b_U2_TPS26600_EVM_PCB_Layers.png](02b_U2_TPS26600_EVM_PCB_Layers.png) | TI `SLVUAV3A` p.14–15 | 参考官方 EVM 顶/底层铺铜分区、大电流 `IN/OUT` 走铜及 `RTN` 孤岛散热过孔阵列 |
| 3a | **`U6A` + `Q1/Q2`** | `TPS26630RGET`（QFN-24）+ `CSD19537Q3` + `BSS138`（24 V 6 A 动力 eFuse） | [03a_U6A_TPS26630RGET_QFN24_BFET_Layout_Example.png](03a_U6A_TPS26630RGET_QFN24_BFET_Layout_Example.png) | TI `SLVSE94G` p.39 Fig.9-18 | `Q1(CSD19537Q3)` 与 `Q2(BSS138)` 紧靠 `U6A` 左侧放置，缩短 `BGATE / DRV / IN_SYS` 驱动环路；`U6A` 底部散热焊盘接 **`GND_MAIN`** 并密打散热过孔；`D_M24A1/2` 紧贴 `J_MOT_IN / J_MOT_OUT` XT30 |
| 3b | **`U6A`** | `TPS26630-33EVM` 实板参考 | [03b_U6A_TPS26630_EVM_PCB_Layers.png](03b_U6A_TPS26630_EVM_PCB_Layers.png) | TI `SLVUBI8A` p.14–15 | 参考官方 6 A EVM 大电流覆铜宽度、`Q1/Q2` 位置关系及多过孔散热布局 |
| 4 | **`U8`** | `LMR36510ADDAR`（HSOIC-8，24 V→5 V Buck） | [04_U8_LMR36510ADDAR_SyncBuck_Layout_Example.png](04_U8_LMR36510ADDAR_SyncBuck_Layout_Example.png) | TI `SNVSBD7B` p.28 Fig.8-24 | **`C_H_B1(2.2µF)` 与 `C_H_B2(220nF)` 高频输入环路必须极短**紧贴 `VIN/GND` 脚；`SW` 节点铺铜尽量紧凑（勿大面积铺铜辐射）；`RFBT_H/RFBB_H` 紧靠 `FB` 脚且 `FB` 走线远离电感 `L_H1` 与 `SW`（走底层并从输出电容后取样）；底部散热盘密打地过孔 |
| 5a | **`U14`** | `TPS7B8250QKVURQ1`（40 V→5 V 隔离 CAN LDO 散热范例） | [05a_U14_TPS7B82_Thermal_Layout_Example.png](05a_U14_TPS7B82_Thermal_Layout_Example.png) | TI `SLVSDQ0K` p.15 Fig.7-3 | 位于 `GND_REF_ISO` 隔离域内；CAN 短路时热耗达 `0.81 W`，**散热焊盘外扩尽量大的 `GND_REF_ISO` 铜皮并多打散热过孔**；输入/输出电容紧靠 `IN`/`OUT` |
| 5b | **`U14`** | `TPS7B8250QKVURQ1` `KVU (TO-252-5)` 引脚与焊盘尺寸 | [05b_U14_TPS7B8250QKVURQ1_KVU_TO252_Pinout_and_Pad.png](05b_U14_TPS7B8250QKVURQ1_KVU_TO252_Pinout_and_Pad.png) | TI `SLVSDQ0K` p.3 & p.30 | 实板封装为 5 脚 `TO-252 (KVU)`：`Pin 1=IN, 2=EN, 3 & TAB=GND_REF_ISO, 4=DNC(悬空或接地), 5=OUT` |
| 6 | **`U9`** | `TLV75533PDBVR`（SOT-23-5 `DBV`，5 V→3.3 V LDO） | [06_U9_TLV75533PDBVR_SOT23-5_DBV_Layout_Example.png](06_U9_TLV75533PDBVR_SOT23-5_DBV_Layout_Example.png) | TI `SBVS320D` p.21 Fig.7-7 | `C_H_L2(1µF)`、`C_H_L3(10µF)` 紧贴 `Pin 1(IN)`、`Pin 5(OUT)` 与 `Pin 2(GND)` 形成最小地回流环 |
| 7a | **`U4`** | `ISO1042DWVR`（8-DWV 宽体 SOIC 隔离 CAN） | [07a_U4_ISO1042DWVR_8DWV_Layout_Example.png](07a_U4_ISO1042DWVR_8DWV_Layout_Example.png) | TI `SLLSF09F` p.30 Fig.8-11 | **芯片正下方严禁任何层走线或铺铜（保持 ≥ 2.5–4.0 mm 隔离带）**；`C_U4_1/2` 紧贴左侧 `VCC1/GND1`，`C_U4_3/4` 紧贴右侧 `VCC2/GND2` 并双过孔下地；右侧 `CANH/CANL` 差分平行出线 |
| 7b | **`U4`** | `ISO1042DWVEVM` 实板 PCB 参考 | [07b_U4_ISO1042DWVR_EVM_PCB_Layout.png](07b_U4_ISO1042DWVR_EVM_PCB_Layout.png) | TI `SLLU293` p.4 Fig.5 | 直观参考隔离带边界过孔围栏、去耦电容顺序、`RT_H1/RT_H2 + C_TH1` 分裂终端与 `D_H_CAN2` ESD 直线穿通排布 |
| 8 | **`U5`** | `TCAN1044AVDDFRQ1`（TSOT-23-8 主干 CAN） | [08_U5_TCAN1044AVDDFRQ1_CAN_Layout_Example.png](08_U5_TCAN1044AVDDFRQ1_CAN_Layout_Example.png) | TI `SLLSFJ3D` p.25 Fig.9-5 | `C_U5_5V` 紧贴 `Pin 3(VCC)`，`C_U5_3V` 紧贴 `Pin 5(VIO)`；`D_H_CAN1` 紧贴 `J_REF_MAIN` 入口且走线**直穿无 T 型分支**；差分阻抗 `120 Ω` |
| 9a | **`U3`** | `STM32F105RBT6`（LQFP-64 电源去耦与分层） | [09a_U3_STM32_VDD_VSS_Decoupling_Layout_ST_AN5096.png](09a_U3_STM32_VDD_VSS_Decoupling_Layout_ST_AN5096.png) | ST `AN5096` p.25 Fig.14 | 每对 `VDD/VSS` 紧贴一颗 `100 nF`（`C_MCU1–6`）且先经电容焊盘再打过孔至内层电源/地平面 |
| 9b | **`Y2` + `CX1/CX2`** | 16 MHz 外部无源晶振（3225） | [09b_Y2_16MHz_Crystal_PCB_Layout_TI_SLAA322D.png](09b_Y2_16MHz_Crystal_PCB_Layout_TI_SLAA322D.png) | TI `SLAA322D` p.9 Fig.7–8 | `Y2` 与 `CX1/CX2(12 pF)` 紧靠 `OSC_IN/OSC_OUT` 对称短走线（不打过孔、底下不穿高速/开关线），外围包地并就近回 MCU `VSS` |
| 10 | **全板 ESD/TVS** | `PESD2CANFD36LT-QR`（×3）& `SMBJ33CA/30CA/15A`（×5） | [10_ESD_TVS_Routing_and_Ground_Vias_TI_SLVA680A.png](10_ESD_TVS_Routing_and_Ground_Vias_TI_SLVA680A.png) | TI `SLVA680A` p.4 & p.8 | 全部 TVS/ESD 紧贴外部接插件入口；**信号/电源线先经 TVS 焊盘再到受保护 IC（零 Stub）**；TVS 接地焊盘就近打多颗过孔直连内层完整地平面 |

---

## `PCB1` 整板三域分区速记
1. **域一（左侧/上部，`GND_MAIN` 车体主地）**：`J_24V_CORE`、`U8(LMR36510)`、`U9(TLV75533)`、`U3(STM32F105) + Y2`、`U5(TCAN1044AV)`、`J_REF_MAIN`、`J_SWD`，以及独立 24 V 动力通道 `J_MOT_IN → Q1/Q2 + U6A(TPS26630) → J_MOT_OUT` 与 `J_MOT_CAN_IN → J_8PIN_B`。
2. **全层隔离带（宽 ≥ 2.5–4.0 mm，4 层全挖空禁布）**：仅允许 **`U1(URB2412YMD-20WR3)`** 与 **`U4(ISO1042DWVR)`** 跨接。
3. **域二（右侧，`GND_REF_ISO` 浮地隔离域）**：`U1` 副边 → `U14(TPS7B8250)` + `U4` 副边 → `F1/F2 + RT_H1/2 + C_TH1` → `D_H_CAN2` → `U7(GH1.25-2P)`；以及 `U1` 副边 → **`U2(TPS26600)`（独立 `RTN_HOST` 铜皮孤岛！）** → **`Q_REV(DMP6023LE-13)` + `Q_N1(MMBT5551)`**（`Q_REV` 大面积 Drain 铜皮散热）→ `D_H_OUT` → `J_12V_OUT(XT30)`。
