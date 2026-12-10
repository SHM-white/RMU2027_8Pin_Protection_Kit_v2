# RMU 2027 8 芯重装连接器保护板（V2.2 — 20 W 实板同步）：芯片数据手册、官方参考原理图与本地资料索引

> **说明**：本仓库已将全部核心器件的官方 PDF 数据手册、原厂评估板（EVM）带完整原理图文档、关键原理图高亮 PNG 截图及开源 KiCad 工程下载到本地并完成校验（`%PDF-` 头部与页数完整校验通过），可直接离线对照画板。  
> **V2.2 实板同步注记**：立创 EDA 实板工程已升级至 **20 W 隔离电源 `URB2412YMD-20WR3`（`C970759`）**、全系 **`STM32F105RBT6`（`C8349`）**、`PESD2CANFD36LT-QR`（`C7327370`），Sheet 4 电机 CAN 转发板新增 **`SK310`（`C138941`）**、**`SMD1210-025-60V`（`C3646890`）**、**`RC2512FK-7W51RL`（`C326579`）**；最新实板与 Sheet 4 采购清单请以 [BOM_8Pin_Protection_Boards_v2.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_8Pin_Protection_Boards_v2.csv) 与 [BOM_Sheet4_Motor_CAN_Repeater.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_Sheet4_Motor_CAN_Repeater.csv) 为准，下方 `schematics_ready_to_copy/` Sheet 1–3 为 V2.1 参考图（Sheet 4 为最新定稿基线）。

---

## 一、快速对照画板入口（本地文件夹）

* **1:1 去冗余可抄高清原理图（按实板定稿 BOM 值绘制）**：[`schematics_ready_to_copy/`](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/)
  * **第 1 张（模块侧小板 `Module Board`）**：[Sheet1_Module_Board_Clean_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet1_Module_Board_Clean_Schematic.png) ｜ [PDF 版](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet1_Module_Board_Clean_Schematic.pdf)
  * **第 2 张（车体主控侧第 1 页 `Host Board Sheet 1`）**：[Sheet2_Host_Board_Sheet1_Ref12V_and_CAN_Gateway.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet2_Host_Board_Sheet1_Ref12V_and_CAN_Gateway.png) ｜ [PDF 版](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet2_Host_Board_Sheet1_Ref12V_and_CAN_Gateway.pdf)
  * **第 3 张（车体主控侧第 2 页 `Host Board Sheet 2`）**：[Sheet3_Host_Board_Sheet2_Motor24V_and_CAN.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet3_Host_Board_Sheet2_Motor24V_and_CAN.png) ｜ [PDF 版](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet3_Host_Board_Sheet2_Motor24V_and_CAN.pdf)
  * **第 4 张（双端通用电机 CAN 转发板 `Sheet 4 Rev2`）**：[Sheet4_Motor_CAN_Repeater_Clean_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet4_Motor_CAN_Repeater_Clean_Schematic.png) ｜ [PDF 版](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet4_Motor_CAN_Repeater_Clean_Schematic.pdf)
* **投板前总览与逐引脚接线手册（V2.2 20 W + Sheet 4 同步）**：[Schematic_Design_Reference_and_Audit_v2.1.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/Schematic_Design_Reference_and_Audit_v2.1.md)
* **PCB 布线规范与全网络线宽指南（V2.2 20 W + Sheet 4 同步）**：[PCB_Routing_and_Layout_Guidelines_v2.1.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/PCB_Routing_and_Layout_Guidelines_v2.1.md)
* **完整 BOM 采购清单**：
  * 主板与模块板：[BOM_8Pin_Protection_Boards_v2.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_8Pin_Protection_Boards_v2.csv)
  * 电机 CAN 通用转发板（Sheet 4 单板 BOM）：[BOM_Sheet4_Motor_CAN_Repeater.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_Sheet4_Motor_CAN_Repeater.csv)
* **详细设计方案（V2.2 20 W 同步定稿）**：[RMU2027_8芯重装连接器隔离保护模块详细设计方案_v2.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/RMU2027_8芯重装连接器隔离保护模块详细设计方案_v2.md)
* **原厂原理图直接截图（250 DPI PNG）**：[`reference_schematics/extracted_png/`](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/)

---

## 二、核心芯片官方数据手册（`datasheets/`，共 21 份已验证 PDF）

### 2.1 12 V 保护与隔离开关芯片
1. **TI `TPS26600RHFR`（60 V 2.23 A 外部分压 OVP 切断 + Auto-Retry 双向 eFuse）**
   * 本地 PDF：[TI_TPS2660_TPS26600RHFR_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS2660_TPS26600RHFR_Datasheet.pdf)（55 页，重点核对第 4–5 页 RHF 封装引脚、第 7–9 页电气与时序表、第 28 页典型应用）
   * 官方链接：https://www.ti.com/lit/ds/symlink/tps2660.pdf
2. **TI 应用笔记 `SLVA934A`（`TPS2660` 反极性输入下 `FLT#`/`SHDN#` 脚防倒灌必读）**
   * 本地 PDF：[TI_SLVA934_TPS2660_ReversePolarity_DigitalPins_AppNote.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_SLVA934_TPS2660_ReversePolarity_DigitalPins_AppNote.pdf)（7 页）
   * 官方链接：https://www.ti.com/lit/pdf/slva934

### 2.2 双 CAN 网关 MCU 与 CAN 物理层芯片
3. **ST `STM32G0B1CBT6`（LQFP-48 双 FDCAN 网关控制器）**
   * 本地 PDF：[ST_STM32G0B1xB_xC_xE_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/ST_STM32G0B1xB_xC_xE_Datasheet.pdf)（165 页，见第 38 页 LQFP48 引脚图与第 47–61 页 AF3 映射表）
   * 官方链接：https://www.st.com/resource/en/datasheet/stm32g0b1cb.pdf
4. **TI `ISO1042DWVR`（5 kV 隔离、±70 V 故障保护 CAN FD 收发器，车体侧裁判支路）**
   * 本地 PDF：[TI_ISO1042_Isolated_CAN_Transceiver_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_ISO1042_Isolated_CAN_Transceiver_Datasheet.pdf)（48 页）
   * 官方链接：https://www.ti.com/lit/ds/symlink/iso1042.pdf
5. **TI `TCAN1042HGVDRBRQ1`（±70 V 故障保护、带 `VIO`、VSON-8 封装 CAN 收发器，模块侧外口/可选 `U7`）**
   * 本地 PDF（工业版）：[TI_TCAN1042H_NonIsolated_70V_CAN_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TCAN1042H_NonIsolated_70V_CAN_Datasheet.pdf)（41 页）
   * 本地 PDF（车规 Q1 版）：[TI_TCAN1042HV_Q1_Automotive_CAN_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TCAN1042HV_Q1_Automotive_CAN_Datasheet.pdf)（51 页，含 `TCAN1042HGVDRBRQ1` 订购码）
   * 官方链接：https://www.ti.com/lit/ds/symlink/tcan1042h.pdf / https://www.ti.com/lit/ds/symlink/tcan1042v-q1.pdf
6. **TI `TCAN1044AVDDFRQ1` / `TCAN1044AVDRBRQ1`（±58 V、必须带 `V` 后缀 `VIO` 引脚的 CAN FD 收发器）**
   * 本地 PDF：[TI_TCAN1044A_TCAN1044AV_Q1_CAN_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TCAN1044A_TCAN1044AV_Q1_CAN_Datasheet.pdf)（42 页）
   * 官方链接：https://www.ti.com/lit/ds/symlink/tcan1044a-q1.pdf

### 2.3 隔离 12 V DC-DC 模块
7. **RECOM `REM10-2412SW/C`（推荐首选：9–36 V 4:1 宽压 10 W，仅 12 pF 典型隔离电容）与 `REM6` 对比**
   * 本地 PDF（10 W）：[RECOM_REM10_10W_LowCap_Isolated_DCDC_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/RECOM_REM10_10W_LowCap_Isolated_DCDC_Datasheet.pdf)（7 页，第 6 页为 `C`/`A` 引脚定义）
   * 本地 PDF（6 W）：[RECOM_REM6_LowCap_Isolated_DCDC_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/RECOM_REM6_LowCap_Isolated_DCDC_Datasheet.pdf)（7 页）
   * 官方链接：https://recom-power.com/pdf/Medline_DC-DC/REM10.pdf / https://recom-power.com/pdf/Medline_DC-DC/REM6.pdf
8. **金升阳 `URB2412YMD-20WR3`（实板 20 W 4:1 首选，`C970759`，12 V / 1.67 A）与 `10WR3` / `6WR3` 对比**
   * 20 W 官方链接（立创 `C970759`）：https://www.mornsun.cn/public/uploads/pdf/URB_YMD-20WR3.pdf
   * 本地 PDF（10 W）：[Mornsun_URB_YMD_10WR3_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/Mornsun_URB_YMD_10WR3_Datasheet.pdf)（8 页，第 6 页为卧式封装引脚与推荐焊盘）
   * 本地 PDF（6 W）：[Mornsun_URB_YMD_6WR3_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/Mornsun_URB_YMD_6WR3_Datasheet.pdf)（7 页）
   * 官方链接（10 W / 6 W）：https://www.mornsun.cn/public/uploads/pdf/URB_YMD-10WR3.pdf / https://www.mornsun.cn/public/uploads/pdf/URB_YMD-6WR3.pdf

### 2.4 24 V 电机供电保护与端口 ESD/TVS
9. **TI `TPS26630RGET` / `TPS26631RGET`（60 V 6 A 工业 eFuse，≤ 6 A 电机支路）**
   * 本地 PDF：[TI_TPS2663_TPS26630_TPS26631_6A_eFuse_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS2663_TPS26630_TPS26631_6A_eFuse_Datasheet.pdf)（59 页，含 Pin 7 `OVP`、外接 `B_FET` 与 `PGTH` 使能 `2× I_OL` 说明）
   * 官方链接：https://www.ti.com/lit/ds/symlink/tps2663.pdf
10. **ADI `LTC4368IMS-1#PBF`（100 V 双向断路器，`-50 mV` 对称反向阈值适配急刹回生）**
    * 本地 PDF：[ADI_LTC4368_100V_Bidirectional_Breaker_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/ADI_LTC4368_100V_Bidirectional_Breaker_Datasheet.pdf)（22 页）
    * 官方链接：https://www.analog.com/media/en/technical-documentation/data-sheets/ltc4368.pdf
11. **TI `ESD2CANFD36DBZRQ1`（36 V 双线匹配超低电容 CAN ESD）**
    * 本地 PDF：[TI_ESD2CANFD36_Q1_CAN_ESD_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_ESD2CANFD36_Q1_CAN_ESD_Datasheet.pdf)（20 页）
    * 官方链接：https://www.ti.com/lit/ds/symlink/esd2canfd36-q1.pdf
12. **Bourns `SMBJ` 系列（`SMBJ33CA` 端口双向、`SMBJ15A` 前级、`SMBJ13A` 后级 TVS）**
    * 本地 PDF：[Bourns_SMBJ_Series_SMBJ33CA_SMBJ15A_TVS_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/Bourns_SMBJ_Series_SMBJ33CA_SMBJ15A_TVS_Datasheet.pdf)（6 页）
    * 官方链接：https://www.bourns.com/docs/product-datasheets/smbj.pdf

### 2.5 三域二级降压与 LDO 芯片（V2.1 新增补全）
13. **TI `LMR36510ADDAR`（65 V 1 A 同步降压，`24V→5V_SYS` 与 `12V_MOD_PROT→5V_MOD` BOM 归一）**
    * 本地 PDF：[TI_LMR36510_65V_1A_SyncBuck_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_LMR36510_65V_1A_SyncBuck_Datasheet.pdf)（40 页）
    * 官方链接：https://www.ti.com/lit/ds/symlink/lmr36510.pdf
14. **TI `LMR33620ADDAR` / `TPS54202DDCR`（2 A 级 Buck 备选，适用于更大 5 V 负载扩展）**
    * 本地 PDF：[TI_LMR33620_36V_2A_SyncBuck_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_LMR33620_36V_2A_SyncBuck_Datasheet.pdf)（59 页）、[TI_TPS54202_28V_2A_Buck_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS54202_28V_2A_Buck_Datasheet.pdf)（31 页）
    * 官方链接：https://www.ti.com/lit/ds/symlink/lmr33620.pdf / https://www.ti.com/lit/ds/symlink/tps54202.pdf
15. **TI `TPS7B8250QKVURQ1` / `TPS7B8250QDGNRQ1`（40 V 300 mA 低静态固定 5 V LDO，`12V_ISO_PRE→5V_ISO`）**
    * 本地 PDF：[TI_TPS7B82_Q1_40V_300mA_5V_LDO_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS7B82_Q1_40V_300mA_5V_LDO_Datasheet.pdf)（39 页，实测该系列无 SOT-223 封装，请认准 `KVU` TO-252-5 或 `DGN` HVSSOP-8）
    * 官方链接：https://www.ti.com/lit/ds/symlink/tps7b82-q1.pdf
16. **TI `TLV75533PDBVR`（500 mA `5V→3.3V` LDO）与 `TPS7A2033PDBVR`（低噪 300 mA 备选）**
    * 本地 PDF：[TI_TLV755P_500mA_3V3_LDO_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TLV755P_500mA_3V3_LDO_Datasheet.pdf)（51 页）、[TI_TPS7A20_300mA_3V3_LDO_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS7A20_300mA_3V3_LDO_Datasheet.pdf)（63 页）
    * 官方链接：https://www.ti.com/lit/ds/symlink/tlv755p.pdf / https://www.ti.com/lit/ds/symlink/tps7a20.pdf

---

## 三、官方评估板原理图、提取 PNG 与开源硬件（`reference_schematics/`）

### 3.1 官方 EVM 原理图与硬件指南（9 份已验证 PDF）
*(注：部分早期网上检索的错配文献号如 `SLLU237`/`SLVUBF9` 已清理剔除，以下全部经人工与 PDF 页内容核对 100% 匹配本项目器件。)*

1. **TI `TPS26600-02EVM` 评估板完整原理图与 Layout（`SLVUAV3A`）**
   * 本地 PDF：[TI_SLVUAV3A_TPS26600-02EVM_Schematic_and_Layout.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLVUAV3A_TPS26600-02EVM_Schematic_and_Layout.pdf)（23 页，第 3 页为完整原理图，展示 `RTN` 与 `GND` 正确隔离画法）
   * 提取 PNG：[EVM_TPS26600_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_TPS26600_Schematic.png)
2. **TI `TPS26630-33EVM` 评估板完整原理图与 Layout（`SLVUBI8A`）**
   * 本地 PDF：[TI_SLVUBI8A_TPS26630-33EVM_Schematic_and_Layout.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLVUBI8A_TPS26630-33EVM_Schematic_and_Layout.pdf)（24 页，第 16 页完整原理图含 `CSD19537Q3 + BSS138` 外接 `B_FET` 电路）
   * 提取 PNG：[EVM_TPS26630_BFET_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_TPS26630_BFET_Schematic.png)
3. **TI `ISO1042DWVEVM` 8-SOIC 宽体隔离 CAN 原理图与 Layout（`SLLU293`）**
   * 本地 PDF：[TI_SLLU293_ISO1042DWVEVM_8Pin_SOIC_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLLU293_ISO1042DWVEVM_8Pin_SOIC_Schematic.pdf)（11 页，第 4 页原理图+4层隔离参考）
   * 提取 PNG：[EVM_ISO1042DWV_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_ISO1042DWV_Schematic.png)
4. **TI `ISO1042DWEVM` 16-SOIC 原理图（`SLLU269`）**：[TI_SLLU269_ISO1042DWEVM_16Pin_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLLU269_ISO1042DWEVM_16Pin_Schematic.pdf)（12 页）
5. **TI `TCAN Evaluation Module`（`TCAN1042`/`TCAN1044` 通用 EVM 原理图 `SLLU234A`）**
   * 本地 PDF：[TI_SLLU234_TCAN_Generic_EVM_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLLU234_TCAN_Generic_EVM_Schematic.pdf)（16 页，第 3 页含 `VIO`/`STB` 跳线及 SOT-23 ESD 接法）
   * 提取 PNG：[EVM_TCAN1042_Generic_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_TCAN1042_Generic_Schematic.png)
6. **TI `TIDA-01487` 单级隔离 CAN FD 中继参考设计（`TIDUDB5`）**：[TI_TIDUDB5_TIDA-01487_Isolated_CAN_Repeater_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_TIDUDB5_TIDA-01487_Isolated_CAN_Repeater_Schematic.pdf)（17 页）
7. **ST `NUCLEO-G0B1RE` 官方核心板完整原理图（`MB1360 Rev C-02`）**
   * 本地 PDF：[ST_MB1360_NUCLEO-G0B1RE_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/ST_MB1360_NUCLEO-G0B1RE_Schematic.pdf)（10 页，第 3–4 页展示 `STM32G0B1` 电源滤波、HSE 晶振、`NRST` 及 `BOOT0/SWD` 标准回路）
   * 提取 PNG：[ST_MB1360_Nucleo_G0B1_Sheet3.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/ST_MB1360_Nucleo_G0B1_Sheet3.png)
8. **ST `NUCLEO-G0B1RE` 用户手册（`UM2324`）**：[ST_UM2324_Nucleo64_STM32G0B1RE_MB1360_Manual.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/ST_UM2324_Nucleo64_STM32G0B1RE_MB1360_Manual.pdf)（45 页）
9. **ST `AN5096` STM32G0 系列硬件开发权威指南**：[ST_AN5096_STM32G0_Hardware_Development.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/ST_AN5096_STM32G0_Hardware_Development.pdf)（35 页）

### 3.2 其他关键提取原理图 PNG（`reference_schematics/extracted_png/`）
* `LTC4368` 典型背靠背电路：[LTC4368_Typical_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/LTC4368_Typical_Schematic.png)
* `LMR36510` 5 V 降压参考：[LMR36510_5V_Buck_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/LMR36510_5V_Buck_Schematic.png) 、[LMR36510_Typical_App_Curve_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/LMR36510_Typical_App_Curve_Schematic.png)
* `TPS26600` 典型应用电路：[TPS26600_Typical_App_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/TPS26600_Typical_App_Schematic.png)
* 隔离 DC-DC 封装引脚对比：[Mornsun_URB2412YMD_10WR3_Pinout_Footprint.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/Mornsun_URB2412YMD_10WR3_Pinout_Footprint.png) 、[RECOM_REM10_Pinning_C_and_A.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/RECOM_REM10_Pinning_C_and_A.png)

### 3.3 开源 KiCad 工程与官方规则参考
* **GitHub `Valpatel/gyropup`（原生 KiCad `LTC4368` 保护工程，已下载至本地）**：
  * KiCad 原理图：[pan-cutoff.kicad_sch](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/pan-cutoff.kicad_sch)
  * KiCad 符号库：[candidate.kicad_sym](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/candidate.kicad_sym)
  * 矢量预览图：[pan-cutoff.svg](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/pan-cutoff.svg)
  * 设计说明：[README.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/README.md)
* **GitHub `Bruhdows/klink`（`TPS26600 + TPS26630RGER` 规范参考）**：[klink_tps26600_tps26630_spec.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/klink_tps26600_tps26630_spec.md)
* **RMU 2027 官方答疑公示面板**：https://qingflow.com/appView/g79clgn1kk02/shareView/g79clh9dkk02
