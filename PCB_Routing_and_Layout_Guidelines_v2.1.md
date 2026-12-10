# RMU 2027 8 芯重装连接器隔离保护模块：PCB 布线规范与全网络线宽指南（V2.2 — 20 W 实板同步版）

> **适用对象**：车体侧隔离保护板（Host Board）与模块侧保护小板（Module Board）的 **布局完成后布线、铺铜与投板前 DRC 终检**。  
> **器件基线**：以当前实板 [BOM_8Pin_Protection_Boards_v2.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_8Pin_Protection_Boards_v2.csv) 为准，同时兼容 [RMU2027_8芯重装连接器隔离保护模块详细设计方案_v2.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/RMU2027_8芯重装连接器隔离保护模块详细设计方案_v2.md) 与 [Schematic_Design_Reference_and_Audit_v2.1.md](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/Schematic_Design_Reference_and_Audit_v2.1.md) 中的备选方案（`REM10-2412SW/C`、`LTC4368-1`、`STM32G0B1CBT6`），所有芯片规则均已逐条核对本地 `./datasheets/` 与 `./reference_schematics/` 原厂 PDF。

---

## 〇、布线前原理图/BOM 实板基线核对（20 W 同步版）

正式拉线与铺铜前，务必核对当前工程与 [BOM_8Pin_Protection_Boards_v2.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_8Pin_Protection_Boards_v2.csv) 的一致性：
1. **20 W 隔离电源与两级 `TPS26600RHFR` 限流参数**：
   * 主机侧隔离 DC-DC 已升级为 **20 W 4:1（9–36 V → 12 V / 1.67 A）`U1 = URB2412YMD-20WR3`**（LCSC `C970759`，配原边 `C1 = 100 µF/50 V` + 副边 `C2 = 100 µF/25 V` 电解电容）。
   * **当前工程实板参数**：主机 `U2` 已修正为 `R_ILIM_H = 7.5 kΩ`（`1.60 A`，严格低于 `U1` 额定 `1.67 A` 与 OCP ≥ `1.84 A`）、`C_dVdT_H = 47 nF`（~`4.5 ms`）；模块 `U4`（旧称 `U10`）当前为 `R7 = 7.5 kΩ`（`1.60 A`）、`C8 = 100 nF`（~`9.6 ms`）；两板 OVP/UVLO 精密分压均为 **`102 kΩ - 4.75 kΩ - 10.0 kΩ`（0.1%）**。
   * **实装分级调优提示**：若希望模块短路时严格先于主机侧限流，可在贴片时顺手把 Module 0603 `R7` 焊为 **`8.2–12 kΩ`（`1.46–1.00 A`）**（不改 PCB 打板）。
2. **主机侧 `U2` 与模块侧 `U4` 关键脚**：
   * 模块侧 `U4 Pin 22 (FLT#)` **必须完全悬空不拉线**（防 `-28 V` 反接按 TI `SLVA934A` 烧芯片）。
   * 所有 `N.C.` 脚在原理图中置“非连接”标识，PCB 中**保持无网络悬空、铺铜自动避让**。
3. **当前实板 BOM 器件与位号核对**：
   * **Host Board (`PCB1`)**：`U1 = URB2412YMD-20WR3`（20 W，`PWRM-TH_URBXXXXYMD-15WR3-2`）、`U2 = TPS26600RHFR` + `Q_REV (DMP6023LE-13)` / `Q_N1 (MMBT5551)` / `D1,D2 (1N4148W)`（偏置已同步修正为 `R_BPU=47k, R_BPD=24.9k, R_SEN=10k 1206, R_GS=100k, R_GC=10k`）、`U3 = STM32F105RBT6` (LQFP-64)、`U4 = ISO1042DWVR`、`U5 = TCAN1044AVDDFRQ1`、`U6A = TPS26630RGET` + `Q1 (CSD19537Q3)` / `Q2 (BSS138)`、`U8 = LMR36510ADDAR`、`U9 = TLV75533PDBVR`、`U14 = TPS7B8250QKVURQ1`、`J_SWD = 532610471`、`D_H1 = SMBJ30CA`；裁判支路输出口已拆分为 **`J_12V_OUT (XT30UPB-M)`**（15 A 大电流防反接）+ **`U7 (GH1.25-2P卧贴)`**（`Pin 1=CANL, Pin 2=CANH`）。
   * **Module Board (`PCB2`，已完成 4 层布线与复检)**：`U4 = TPS26600RHFR`、`U6 = STM32F105RBT6` (LQFP-64) + `X1 (16 MHz)` + `CN1 (532610471)`、`U8 = LMR36510ADDAR`、`U10 = TLV75533PDBVR`、`U9 = TCAN1042HGVDRBRQ1`（外口 + 背面 `F1/F2/R14/R17/C26`）、`U2 = TCAN1044AVDRBRQ1`（内口 + DNP `R4/R5/C10`）；电源口拆分为 2Pin 大电流焊盘 `U5`（输入）/`U1`（输出），CAN 口为 `U7`/`U3`（`GH1.25-2P`），4 颗安装孔 `SCREW1–4`（M3 NPTH + Ø7 mm 全层禁布）。

---

## 一、叠层结构、地平面分割与安全间距红线

### 1.1 推荐板层叠构（优先 4 层板）

对照 `TI ISO1042` 手册（第 28–29 页 Fig. 8-9）与 `TI LMR36510` 手册（第 27 页）建议，**强烈推荐使用 4 层板**（如嘉立创标准 `JLC04161H-7628` 叠层，板厚 `1.6 mm`）：

| 板层 | 推荐分配 | 铜厚建议 | 说明 |
| :---: | :--- | :---: | :--- |
| **L1（Top）** | 关键信号（CAN 差分、高速时钟）+ 局部大电流铜皮 | **1 oz**（主机板大电流可选 2 oz） | 高速信号与去耦电容尽量不换层 |
| **L2（Inner1）** | **完整参考地平面**（Host：`GND_MAIN` \| 隔离带 \| `GND_REF_ISO`；Module：`GND_REF_ISO`） | 0.5 oz / 1 oz | 为 L1 的 CAN 差分、Buck 与 MCU 提供低阻抗回流；**严禁让 `RTN_HOST` / `RTN_MOD` 连入该层地平面！** |
| **L3（Inner2）** | 电源铜皮（`5V` / `3.3V` / `24V_CORE` / `12V`）+ 次要信号 | 0.5 oz / 1 oz | 与 L2 构成电源-地耦合；Host 板同样遵守隔离带挖空 |
| **L4（Bottom）** | 低速控制线 + 功率散热铺铜（`RTN` 底层孤岛、`MOT_24V` 并联铜皮、`TPS7B8250` 背面散热） | **1 oz**（主机板大电流可选 2 oz） | 大电流与散热区域与 L1 通过过孔阵列上下并联 |

> **若 Module Board 或验证板采用 2 层板**：
> * 必须保证 `CANH/CANL` 与 `LMR36510` 下方的底层 `GND_REF_ISO` 尽量完整不被长线割裂；
> * `U10 Pin 17 (GND)` 需按 `TPS26600` 手册 Fig. 72 经底层粗线（≥ 15–20 mil）绕出 `RTN_MOD` 孤岛并汇入顶层 `GND_REF_ISO` 主地。

### 1.2 隔离带与四大独立网络域红线

1. **Host Board 全层隔离带（最核心安规/检录红线）**：
   * 在 **`GND_MAIN` 域** 与 **`GND_REF_ISO` 域** 之间，**所有铜层（L1–L4）、铺铜、走线、过孔、焊盘、测试点**必须保留 **≥ 2.5–4.0 mm 全层禁布隔离带**（若使用 `RECOM REM10-2412SW/C`，原副边焊盘间保持 **≥ 8 mm** 净空）。
   * 全板**仅允许两个器件跨越隔离带**：`U1`（隔离 DC-DC 模块）与 `U4`（`ISO1042DWVR` 宽体隔离 CAN 收发器）。两者正下方所有板层禁止有任何走线、过孔或铜皮侵入。
2. **两颗 `TPS26600RHFR` 私有 `RTN` 孤岛**：
   * 主机 `U2` 的 `RTN_HOST` 与模块 `U10` 的 `RTN_MOD` 均为**悬浮独立铜皮孤岛**，**严禁在任何一层与 `GND_REF_ISO` 短接**。
   * 在 4 层板中，内层 `GND_REF_ISO` 地平面经过 `RTN_HOST` / `RTN_MOD` 过孔时靠反焊盘（Anti-pad）自然隔离，建议在 `RTN` 孤岛正下方的内层地平面上**适当加大反焊盘或局部挖空**，避免 `RTN` 与 `GND_REF_ISO` 间产生过高寄生电容或耐压风险。
3. **Module Board 机械安装孔绝缘**：
   * 模块侧 4 颗 M3 固定孔（`SCREW1–4`）**严禁接 `GND_REF_ISO`**（孔环无铜/无网络，且周围 ≥ 1.5–2.0 mm 铺铜退让），防止螺丝将浮地 `GND_REF_ISO` 短接到金属机壳 `GND_MAIN`。

### 1.3 立创 EDA 安全间距（Clearance）规则建议

| 规则类别 | 推荐最小间距 | 适用网络对 |
| :--- | :---: | :--- |
| 常规低压数字/模拟间距 | **6–8 mil**（0.15–0.20 mm） | `3.3V`、`5V`、MCU GPIO、SWD、晶振 |
| 高压/故障电位差间距（强烈建议单独建规则） | **≥ 15–20 mil**（0.38–0.50 mm） | `REF_12V+`、`12V_ISO_PRE`、`12V_MOD_PROT`、`RTN_HOST`、`RTN_MOD`、`24V_CORE`、`MOT_24V+` 各自之间，以及它们与 `GND` 铜皮之间（防止 ±28 V 故障拉近爬电或回流连锡） |
| 隔离带爬电/电气间隙（Host Board） | **≥ 2.5–4.0 mm**（100–160 mil） | `GND_MAIN` 域全部网络 ↔ `GND_REF_ISO` 域全部网络 |
| 铜皮到板边 / 安装孔边距 | **≥ 20–40 mil**（0.5–1.0 mm） | 所有铜皮与走线距板框、槽孔、M3 螺丝孔 |

---

## 二、全网络推荐线宽、铜皮与过孔载流表（直接照配网络类）

> **选型基准**：按 IPC-2152 温升 ΔT ≤ 10–15 °C、外层 **1 oz** 铜厚计算，同时满足 TI eFuse 手册 **“高电流路径按 ≥ 2× 满载电流设计”** 原则（若外层用 **2 oz** 铜厚，载流宽度可缩减约 35–40%；内层 **0.5 oz** 载流减半，大电流优先走外层或双层并联）。

| 网络分类 | 涉及具体网络名 | 正常 / 故障峰值电流 | 推荐线宽 / 铜皮（1 oz 外层） | 布线与过孔要点 |
| :--- | :--- | :---: | :---: | :--- |
| **24 V 电机主动力**（`U6A: TPS26630` 6 A 方案） | `24V_MOT_IN`、`IN_SYS`、`Q1_D/S`、`MOT_24V+`、`MOT_24V-` | 6 A 满载 / 12 A 瞬态裕量 | **直接铺铜皮，有效宽 ≥ 120–160 mil（3.0–4.0 mm）**；推荐 L1 + L4 双面并联铺铜 | 按 TI 手册需 2× 满载裕量；换层打 **≥ 12 个** `0.3/0.6 mm` 过孔；大电流路径可适当阻焊开窗加锡 |
| **24 V 电机大电流**（备选 `LTC4368-1` 15–25 A） | `24V_MOT_IN`、`M1/M2`、`R_SENSE`、`MOT_24V±` | 15–25 A 持续 | **2 oz 铜厚，双面+内层并联铺铜 ≥ 240–400 mil（6–10 mm）+ 开窗堆锡** | 过孔阵列 ≥ 25–30 个；`R_SENSE` 两端焊盘外侧进大电流，内侧引开尔文线 |
| **24 V 核心输入**（Host，20 W 隔离源 + 逻辑） | `24V_CORE`（至 `U1`、`U8`） | 1.0–1.2 A 满载 / 1.5 A 瞬态 | **40–50 mil**（1.0–1.25 mm）或局部铺铜 | 从 `J_24V_CORE` 经 `D_H1 (SMBJ30CA)`、`C1 (100 µF)` 和高频电容后分两路至 `U1` 与 `U8` |
| **12 V 隔离主供电**（20 W 大功率预留） | `12V_ISO_PRE`、`REF_12V+`、`U2_OUT`、`12V_MOD_PROT` | 1.5–1.67 A 满载 / ~2.0 A 限流峰值 | **直接局部宽铜皮（有效宽 ≥ 60–100 mil / 1.5–2.5 mm）** | 换层至少 **4–6 个**过孔；连接器 → TVS → 大电容 → 芯片按直线过流；单针接口载流须 ≥ 2 A |
| **5 V 电源轨** | `5V_SYS`、`5V_ISO`、`5V_MOD` | 0.05–0.25 A | **20–30 mil**（0.50–0.75 mm） | 给 CAN 收发器 `VCC` 供电分支 ≥ 15–20 mil，去耦电容紧贴引脚 |
| **3.3 V 电源轨** | `3.3V_SYS`、`3.3V_MOD` | 0.05–0.15 A | **15–20 mil**（0.38–0.50 mm）（进 MCU/收发器引脚局部缩至 10–12 mil） | 每组 `VDD/VSS` 先过 `100 nF` 电容再进芯片脚 |
| **Buck 开关节点** | `U8/U15 SW`（Pin 8 → 22 µH 电感） | ~0.5–1.0 A 脉冲 | **短而宽的铜皮（30–50 mil 宽，长度尽量 < 3–5 mm）** | **严禁铺成大片铜皮**（减小 EMI 辐射面积）；电感下方避开敏感线 |
| **Buck 自举与内部 LDO** | `BOOT`（Pin 7–8）、`VCC`（Pin 6） | 瞬态驱动电流 | **12–15 mil**（0.30–0.38 mm）短宽线 | 紧贴芯片引脚完成回路，不换层 |
| **CAN 差分总线** | `REF_CAN_H/L`、`MOT_CAN_H/L`、`CAN_MAIN_H/L`、`DJI_CAN_H/L` | 差分信号（1 Mbps） | **120 Ω 差分阻抗**：常规嘉立创 4 层板（7628）约 **6–8 mil 线宽 / 8–10 mil 线距**（以板厂阻抗工具实算为准） | 紧耦合并行、等长（误差 < 50 mil）、45°/圆弧拐角、尽量少换层、下方参考地完整 |
| **CAN 保护终端支路** | `F1/F2` ↔ `RT1/RT2` ↔ `C_T1/C_TH1` | 正常微安级 / 28 V 故障动作前数百 mA | **15–20 mil**（0.38–0.50 mm） | 从 CAN 主干**侧边短 T 型分支**引出（分支总长 ≤ 1–3 cm）；中点电容地端打 **≥ 2 个过孔** |
| **MCU 逻辑与调试** | `CAN_TX/RX`、`SWDIO/SWCLK`、`NRST`、`STB` | < 10 mA | **6–8 mil**（0.15–0.20 mm） | `TXD/RXD` 远离 `SW` 和 24 V 铜皮；`22 Ω` 串阻靠收发器 `RXD` 端 |
| **16 MHz 晶振** | `OSC_IN`、`OSC_OUT`（`Y2` ↔ `U3/U13`） | 敏感时钟 | **6–8 mil**，双线等长尽量短（< 10 mm） | 周围包地 + 过孔屏蔽；正下方禁走其他线 |
| **精密阈值 / 采样线** | `UVLO`、`OVP`、`ILIM`、`dVdT`、`PGTH`、`FB` | 微安级高阻节点 | **6–10 mil**（0.15–0.25 mm），**极短直连** | 严禁贴近 `SW`、电感、CAN 总线或 24 V 开关路径；分压电阻就近接 `RTN` / `GND` |
| **隔离孤岛与地铜皮** | `GND_MAIN`、`GND_REF_ISO`、`RTN_HOST`、`RTN_MOD` | 散热 + 回流 | **整面铺铜** | 过孔规格统一推荐 **`0.3 mm` 钻孔 / `0.6 mm` 焊盘**（单孔按 0.6–0.8 A 留裕量）；QFN 底部散热焊盘过孔 `0.25–0.3 mm` 并做塞孔/盖油 |

---

## 三、分模块原厂布线规范与避坑细则

### 3.1 `TPS26600RHFR` 12 V 保护级（主机 `U2` & 模块 `U10`）+ 反压阻断（`Q_REV`）

> 依据：[TI_TPS2660_TPS26600RHFR_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS2660_TPS26600RHFR_Datasheet.pdf) 第 39–41 页（12.1–12.2，Figure 72）及 [TI_SLVUAV3A_TPS26600-02EVM_Schematic_and_Layout.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLVUAV3A_TPS26600-02EVM_Schematic_and_Layout.pdf) 第 14–15 页。

1. **端口防护“一字过流”顺序**：
   * 输入端严格按 **连接器 → `SMBJ33CA` → `10 µF (1210)` → `100 nF (0603)` → `U10/U2 IN (Pin 8,9)`** 顺次连接，不要把 TVS 或高频电容挂在长分支上；
   * 输出端 `OUT (Pin 23,24)` 就近接 `47 µF (1210)` 与 `SMBJ13A`（模块侧）或直进 `Q_REV Source`（主机侧）。
2. **`RTN_HOST` / `RTN_MOD` 孤岛规范**：
   * 芯片底部 `PowerPad (Pin 25)` 焊至独立 `RTN` 铜皮，中间打 **3×3（或 2×2）散热过孔（`0.25–0.3 mm` 孔径）**直连底层 `RTN` 散热铜皮（**4 层板下单务必勾盘中孔树脂塞孔；2 层板做背面盖油**防止吸锡虚焊）。
   * **`RTN` 铜皮与周边 `GND_REF_ISO` / `REF_12V+` / `12V_MOD_PROT` 保持 ≥ 15–20 mil 干净间距**；不要把 `RTN` 铜皮和过孔挤到芯片顶部 `N.C.` 引脚上方与 `GND_REF_ISO` 贴边。
   * **`N.C.` 脚（Pin 1–7, 11, 16, 21）保持无网络悬空、铺铜自动避让**，绝对不要连到 `GND_REF_ISO`。
3. **`Pin 17 (GND)` 走线**：
   * **4 层板**：从 `Pin 17` 出来直接打过孔连入 L2 内层 `GND_REF_ISO` 平面（不要在底层拉长线去切穿 `R_ILIM` 下方并割裂底层 `RTN` 孤岛）；
   * **2 层板**：按手册 Fig. 72 从 `Pin 17` 打过孔到底层，用 **15–20 mil** 走线绕出 `RTN` 孤岛后过孔连回顶层 `GND_REF_ISO` 粗地排。
4. **外围小元件回流**：`R1/R2/R3`（UVLO/OVP 分压）、`R_ILIM`、`C_dVdT`、`MODE` 全部用最短线直接连到各自芯片的 `RTN` 铜皮；**`R_ILIM` 走线务必最短且严禁与任何开关线平行耦合**。
5. **主机侧反压阻断级（`Q_REV: DMP6023LE-13` + `Q_N1: MMBT5551`）**：
   * `DMP6023LE-13`（SOT-223）的 `Source` 与 `Drain`（大背片）用宽铜皮连 `U2 OUT` 与 `REF_12V+`；
   * `R_GS (100 kΩ)` 与 `DZ1 (BZT52C15)` 紧贴 `Q_REV` 的 `G–S` 脚；`R_BLEED (10 kΩ 1206)` 靠近连接器 `REF_12V+` 侧放置并留出散热空间。

---

### 3.2 `TPS26630RGET` + 外接 `B_FET`（主机 `U6A` 24 V 保护）

> 依据：[TI_TPS2663_TPS26630_TPS26631_6A_eFuse_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS2663_TPS26630_TPS26631_6A_eFuse_Datasheet.pdf) 第 38–39 页（9.6.1–9.6.2，Figure 9-18）及 [TI_SLVUBI8A_TPS26630-33EVM_Schematic_and_Layout.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLVUBI8A_TPS26630-33EVM_Schematic_and_Layout.pdf) 第 14–15 页。

1. **外接 `B_FET` 高速关断小环路（TI 手册强约束）**：
   * **`Q1 (CSD19537Q3)` 的 `Drain` 必须用宽铜皮紧贴直连 `U6A IN (Pin 1, 2)`**；
   * **快速下拉管 `Q2 (BSS138)` 的 `Drain`/`Source` 必须紧挨着 `Q1` 的 `Gate`/`Source` 走线，形成极短最小回路**（确保反灌瞬间迅速泄放 `Q1` 栅极电荷）；
   * `IN_SYS` 旁路电容（`C_U6A_IN`）紧贴 `Pin 5 (IN_SYS)` 与 `Pin 8 (GND)`，减小输入瞬态环路。
2. **与 `TPS26600` 的关键区别**：
   * `TPS26630RGET` **没有独立 `RTN` 孤岛**！其 `Pin 8 (GND)` 与底部 `PowerPad` **直接大面积连至 `GND_MAIN`**（多过孔直连内层/底层 `GND_MAIN` 散热）；`Pin 19–24 (N.C.)` 保持悬空避让。
3. **功率铜皮与散热**：
   * 从 `J_MOT_IN` → `D_M24A1 (SMBJ33CA)` → `Q1 (S→D)` → `U6A (IN→OUT)` → `D_M24A2` → `J_MOT_OUT` 全程走 **宽铜皮（≥ 120–160 mil，双面并联 + ≥ 12 个过孔）**；
   * `R_A_ILIM (3.01 kΩ)`、`C_A_DVDT (47 nF)`、`R_A1/R_A2/R_A3`（UVLO/OVP）紧贴对应引脚并就近下 `GND_MAIN`。
4. **（备选 `LTC4368-1` 大电流版专用提醒）**：依据 [ADI_LTC4368_100V_Bidirectional_Breaker_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/ADI_LTC4368_100V_Bidirectional_Breaker_Datasheet.pdf) 第 18 页，`SENSE (Pin 9)` 与 `VOUT (Pin 8)` 必须从 `2.0 mΩ` 采样电阻焊盘内侧单独引出**开尔文四线对称走线**直进芯片；`GATE` 走线尽量短直连双 MOS 栅极。

---

### 3.3 `LMR36510ADDAR` 同步降压（主机 `U8` & 模块 `U15`）

> 依据：[TI_LMR36510_65V_1A_SyncBuck_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_LMR36510_65V_1A_SyncBuck_Datasheet.pdf) 第 26–28 页（8.5.1–8.5.2，Figure 8-23/24）。

1. **输入热回路（第一优先级）**：输入陶瓷电容 `220 nF`（`C_H_B2`/`C_B2`）紧贴 `Pin 2 (VIN)` 和 `Pin 1 (PGND)` 放置，`2.2 µF`（`C_H_B1`/`C_B1`）紧随其后，用短宽铜皮连接并就近打多个地孔下内层地平面。
2. **`SW` 开关节点（Pin 8 → 22 µH 电感）**：用短而宽的铜皮直接把 `Pin 8` 连到电感焊盘，**总面积控制在刚好满足过流即可，绝不要大面积铺 `SW` 铜皮**；功率电感正下方尽量不走反馈线、时钟线或 CAN 线。
3. **`BOOT` 与 `VCC` 电容**：
   * `100 nF` 自举电容（`C_H_BT`/`C_BT`）用 **12–15 mil** 短宽线紧贴连在 `Pin 7 (BOOT)` 与 `Pin 8 (SW)` 之间；
   * `1 µF` `VCC` 电容（`C_H_VCC`/`C_VCC`）用 **12–15 mil** 短宽线紧贴连在 `Pin 6 (VCC)` 与 `Pin 1 (PGND)` 之间。
4. **`FB` 反馈走线（最容易踩坑）**：
   * 分压电阻 `RFBT (100 kΩ)` 与 `RFBB (24.9 kΩ)` 紧贴 `Pin 5 (FB)`，让 `FB` 敏感节点尽量短；
   * `RFBT` 上端取样点必须从**输出电容 `2 × 22 µF` 的后级正端（远端采样）**拉回，**严禁直接从电感输出焊盘处引线**，且反馈线必须**绕开 `SW` 节点和电感下方**！
5. **散热焊盘**：HSOIC-8 底部 `Thermal Pad` 满焊至本地 `GND`，打 4–6 个散热过孔直连内层/底层地平面；功率回路（`VIN`、`SW`、`PGND`）尽量集中在芯片一侧，把敏感的 `FB` 与模拟地留在安静的另一侧。

---

### 3.4 隔离 DC-DC（`U1`）与 LDO（`U14` / `U9` / `U16`）

> 依据：[Mornsun_URB_YMD_10WR3_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/Mornsun_URB_YMD_10WR3_Datasheet.pdf) 第 5–6 页、[TI_TPS7B82_Q1_40V_300mA_5V_LDO_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS7B82_Q1_40V_300mA_5V_LDO_Datasheet.pdf) 第 15 页、[TI_TLV755P_500mA_3V3_LDO_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TLV755P_500mA_3V3_LDO_Datasheet.pdf) 第 21 页。

1. **`U1 (URB2412YMD-20WR3, 20 W)`** *(若选 10 W 备选 `URB2412YMD-10WR3`，注意两者引脚编号不同)*：
   * 输入滤波电容（`C1 100 µF/50 V` 电解 + `C_U1_IN1 10 µF` + `C_U1_IN2 2.2 µF`）紧贴原边 **`Pin 3 (Vin)` 与 `Pin 2 (GND)`**；
   * 输出储能电容（`C2 100 µF/25 V` 电解 + `C_ISO1 47 µF/25 V` + `C_ISO2 100 nF`）与 `D_ISO1 (SMBJ15A)` 紧贴副边 **`Pin 4 (+Vo)` 与 `Pin 6 (0V)`**；`Pin 1 (Ctrl)` 与 `Pin 5 (Trim)` 悬空；
   * 原边与副边引脚之间严格保持全层隔离带禁布区，**模块正下方禁止跨区走线**。
2. **`U14 (TPS7B8250QKVURQ1, TO-252-5)`**：
   * CAN 支路持续短路时，该 LDO 需承载约 `0.81 W` 压降热耗！其顶部大焊盘（TAB）与 `Pin 3 (GND)` 必须连到尽可能大的 **`GND_REF_ISO` 顶层铜皮**，并在焊盘旁打一排散热过孔连通内层/底层 `GND_REF_ISO`；输入/输出 `10 µF` 电容紧贴 `Pin 1/5`；`Pin 4 (DNC)` 悬空不走线。
3. **`U9 / U16 (TLV75533PDBVR, SOT-23-5)`**：输入/输出 `1 µF` 电容紧贴 `Pin 1 (IN)`、`Pin 2 (GND)`、`Pin 5 (OUT)`，走线短粗直连。

---

### 3.5 CAN 物理层通道（`ISO1042DWVR`、`TCAN1042HGV`、`TCAN1044AV` + ESD + PTC 分裂终端）

> 依据：[TI_ISO1042_Isolated_CAN_Transceiver_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_ISO1042_Isolated_CAN_Transceiver_Datasheet.pdf) 第 28–30 页、[TI_TCAN1042H_NonIsolated_70V_CAN_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TCAN1042H_NonIsolated_70V_CAN_Datasheet.pdf) 第 30–31 页、[TI_TCAN1044A_TCAN1044AV_Q1_CAN_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TCAN1044A_TCAN1044AV_Q1_CAN_Datasheet.pdf) 第 25 页。

1. **主干通道直线最短化**：
   * 严格按 **`连接器 → 紧贴 PESD2CANFD36LT-QR → 直进 CAN 收发器 (CANH/CANL)`** 顺序拉线；
   * 差分线直接“顺路穿过” ESD 芯片的 Pin 1 / Pin 2 焊盘，不要从主干绕远分支去接 ESD；
   * ESD 芯片的 `Pin 3 (GND)` **至少打 2 个过孔**紧贴焊盘直下内层地平面（缩短高频浪涌泄放路径电感）。
2. **PTC + 2512 分裂终端支路放侧边（或背面）**：
   * `F1/F2 (1812L005/90QR)` + `RT1/RT2 (51 Ω 2512)` + `C_T1/C_TH1 (4.7 nF)` 属于并联支路，**摆在 CAN 主干侧边（或板子背面）**，在 ESD 与收发器之间从 `CANH/CANL` 对称引出短 T 型分支（15–20 mil 线宽，分支总长 ≤ 1–3 cm）；
   * 分裂中点电容 `4.7 nF` 地端同样打 **≥ 2 个过孔**下本域地平面；2512 电阻周围稍微留出 1–2 mm 散热间隙，勿紧贴晶振或小电容。
3. **`U4 (ISO1042DWVR)` 专项铁律**：
   * 芯片下方全层保持隔离净空，**零走线、零铺铜、零过孔**；
   * **`VCC2` 退耦电容（`100 nF` + `10 µF`）必须放在顶层紧贴 `Pin 8 (VCC2)` 和 `Pin 5 (GND2)`，且按 TI 手册要求在顶层直接完成与引脚的闭合连接（不经过过孔）**；`VCC1` 电容（`100 nF` + `1 µF`）同理紧贴 `Pin 1/4`。
4. **非隔离收发器（`U5` / `U11` / `U12`）退耦与数字端**：
   * `100 nF` 退耦电容优先紧贴 `VCC (Pin 3)` 与 `VIO (Pin 5)`（把 `R_PU` 上拉电阻与 `R_RX` 串阻往 MCU 侧稍移，不要抢占去耦电容贴近引脚的位置）；
   * 每个去耦电容地端打 **≥ 2 个过孔**；VSON-8/TDFN-8 底部散热焊盘打过孔接本地地；
   * `22 Ω` 阻尼电阻紧靠收发器 `RXD` 输出脚放置；`TXD/RXD` 走线避开 `SW` 开关节点。

---

### 3.6 MCU（`U3 / U13: STM32F105RBT6`）与 16 MHz 晶振布线

> 依据：[ST_AN5096_STM32G0_Hardware_Development.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/ST_AN5096_STM32G0_Hardware_Development.pdf) 第 25–26 页（通用 STM32 硬件布线原则）。

1. **16 MHz 晶振（`Y2` + `CX1/CX2`）**：
   * `OSC_IN` / `OSC_OUT` 走线尽量短（< 10 mm）、对称等长、不打过孔；
   * `CX1/CX2` 与晶振金属外壳接地脚汇集后就近打过孔下地平面；
   * 在顶层晶振外围做**一圈地线包地并间隔打地孔**；晶振正下方表层禁止走线，L2 保持完整地平面屏蔽（严禁 Buck `SW`、CAN 总线或 24 V 线从晶振正下方穿过）。
2. **多组 `VDD/VSS` 去耦**：
   * `STM32F105RBT6`（LQFP-64）每组 `VDD/VSS`（及 `VDDA/VSSA`、`VBAT`）就近配一颗 `100 nF` 电容，**电源线先经过电容焊盘再进入 MCU 引脚**，电容地端直接打过孔进 L2 地平面；`4.7 µF` 储能电容靠近主电源入口。
3. **复位、启动与 SWD**：
   * `NRST` 的 `100 nF` 电容紧贴芯片复位脚；`BOOT0` 下拉 `10 kΩ` 就近接地；
   * `SWDIO` / `SWCLK` 走线远离开关电源与 24 V 线，顺滑引出至 `J_SWD`。

---

## 四、投板前布线 DRC 与人工终检清单（逐项打钩）

布线与铺铜完成后，发板前请逐条核对以下 **15 项门禁**：

* [ ] **1. 原理图与 PCB 同步核对（20 W 基线）**：确认 `U1 = URB2412YMD-20WR3` 引脚（`2=GND, 3=Vin, 4=+Vo, 6=0V`）与 `C1/C2 100 µF` 滤波电容；两板 `TPS26600` OVP/UVLO 分压均为 `102 kΩ - 4.75 kΩ - 10.0 kΩ`（0.1%）；两级限流电阻（Host `7.5 kΩ / 1.60 A`、Module `7.5 kΩ` 贴片可按需换 `8.2–12 kΩ`）及慢启动（Host `47 nF` / Module `100 nF`）、Host `Q_REV` 高裕量偏置（`47k / 24.9k / 10k 1206 / 100k / 10k`）与大电流口 `J_12V_OUT (XT30)` + `U7 (GH1.25-2P)` 已同步。
* [ ] **2. Host Board 隔离带全层透视**：逐层隐藏检查 L1/L2/L3/L4，确认 `GND_MAIN` 与 `GND_REF_ISO` 之间有完整的 **≥ 2.5–4.0 mm** 无铜隔离带，仅 `U1` 和 `U4` 跨接。
* [ ] **3. `RTN` 孤岛零短接与内层清除**：高亮网络 `RTN_HOST` 与 `RTN_MOD`，确认它们**绝对未连到 `GND_REF_ISO`**，顶/底铺铜间距设至 **≥ 15–20 mil**；4 层板中 L3 (`Inner2`) 功率区必须清除 `3.3V` 电源平面，防止 `RTN` 高压过孔穿透低电压数字电源层。
* [ ] **4. `N.C.` 与 `FLT#` 检查**：Host `U2` / `U6A` 与 Module `U4` 的所有 `N.C.` 脚均无网络悬空避让；模块侧 `U4 Pin 22 (FLT#)` 悬空无连线。
* [ ] **5. `TPS26600` 散热盘中孔工艺**：`U2`/`U4` 中间 `PowerPad` 过孔已按板厂工艺设定（4 层板勾盘中孔树脂塞孔，或 2 层板小孔径背面盖油）；4 层板 `Pin 17 (GND)` 直接打孔下 L2 完整地平面，勿在底层拉线割裂 `RTN` 孤岛。
* [ ] **6. `TPS26630` 大电流与 `B_FET` 回路**：`24V_MOT` 路径全线宽铜皮（≥ 120–160 mil 双面并联 + 多过孔）；`Q2 (BSS138)` 与 `Q1 (CSD19537Q3)` `G–S` 回路极短；20 W 隔离 12 V 路径全线宽铜皮（≥ 60–100 mil）。
* [ ] **7. `LMR36510` 开关与反馈检查**：`SW` 铜皮短宽但面积紧凑；`FB` 节点**严禁铺铜**，用 6–10 mil 短细线直连，取样线从输出电容后端引回，未穿过电感下方或贴近 `SW`。
* [ ] **8. `TPS7B8250` 散热铜皮**：Host Board `U14` 的 TAB 已大面积连 `GND_REF_ISO` 并打散热过孔阵列。
* [ ] **9. CAN 差分主干与侧边终端**：连接器 → `PESD2CANFD36LT-QR` → CAN 收发器为最短直线差分对；PTC + 2512 终端位于侧边/背面短 T 型分支（分支线宽 **≥ 15–20 mil**）；`ISO1042 VCC2` 电容顶层直连无过孔。
* [ ] **10. ESD 与功率电容接地过孔**：所有功率入口 TVS/滤波电容、Buck 输入输出热回路电容、CAN ESD 芯片 Pin 3、分裂中点电容、CAN 收发器去耦电容的地端均就近打了 **≥ 2 个过孔**下 L2 地平面。
* [ ] **11. 16 MHz 晶振屏蔽**：`Y2`/`X1` 紧贴 MCU、双线等长、外围包地，正下方 L1 禁布、L2 完整地平面屏蔽。
* [ ] **12. 螺丝孔绝缘**：Module Board 4 颗 M3 螺丝孔（`SCREW1–4`）为 **非金属化孔（NPTH）**且未连 `GND_REF_ISO`，全层放置 Ø6.5–7.0 mm 禁布区（距 3.2 mm 孔边退让 **≥ 1.7–2.0 mm**）。
* [ ] **13. 大封装间距、接口极性与丝印**：`SMBJ`、`1210`、`2512`、`1812`、`TO-252` 器件间留足 ≥ 0.5–1.0 mm 间距；电源口标清 `+12V / GND`、CAN 口标清 `H / L`、SWD 口标清引脚序，丝印不压焊盘、极性标记清晰可见。
* [ ] **14. 死铜与孤岛清理**：铺铜设置勾选“移除死铜”，检查无悬空孤立细长铜皮（特别注意 `RTN` 周围与隔离带边缘）。
* [ ] **15. DRC 零报错**：立创 EDA 运行全项 DRC，确认飞线数为 **0**、间距/开路/短路报错为 **0**。

---

## 五、增补板卡：电机 CAN 通用转发板（Sheet 4）PCB 布线与丝印规范

1. **全板统一单地平面（不割地）**：4 层板推荐 L2 整面铺 `GND_MAIN`（2 层板底层尽量保持完整 `GND_MAIN`），严禁将本板任何铜皮、安装孔（若加 M3 孔也须保持 `GND_MAIN` 或与 A 组绝缘，绝对不可碰 `GND_REF_ISO`）连入 A 组裁判隔离域。
2. **双 `GH1.25-2P` 丝印防呆（最关键工艺）**：因 `J_EXT`（接 8 芯暴露侧 Pin 7=`CAN_H` / Pin 8=`CAN_L`）与 `J_SAFE`（接 MC02/电机安全侧）采用同封装座（`Pin 1=CAN_L, Pin 2=CAN_H`），**必须**在顶层与底层丝印用加粗大字标明 **`8-PIN HV (EXP)` / `J_EXT`** 与 **`MC02/MOTOR (SAFE)` / `J_SAFE`**，以及 `CAN_H / CAN_L` 线序、`XT30PW-M` 丝印 `+ (Pin 2) / - (Pin 1)` 极性、5 颗 LED 含义（`5V 蓝 / 3V3 黄绿 / SYS 黄 / C1 黄绿 / C2 红`）。
3. **电源输入、Buck 热回路与 CAN 通道布线**：
   * `J_PWR` → `F_PWR (1210)` → `D1 (SMBJ33CA)` → `D_REV (SK310 SMA)` → `C2/C3/C18/C20` 走 ≥ 30–40 mil 短宽线（满足 1 A 瞬态浪涌与防反保护）；`LMR36510` 遵循 3.3 节 `SW` 紧缩、`FB` 远端从 `C21/C22` 后级采样。
   * `U4/U5` VSON-8 底部散热焊盘打 2×2 过孔直连 `GND_MAIN`；`C_U4_IO/V1/V2`、`C_U5_IO/V1/V2` 紧贴芯片引脚先过电容再打地孔。
   * `J_EXT` → `D4` → `U4` 主干走 120 Ω 差分对；`F1/F2 + R14/R17 (2512) + C26` 放侧边短 T 分支（≥ 15–20 mil），`2512` 电阻周围留 1–2 mm 散热间隙。
   * 5 颗 `0603 LED` 统一摆放在板边同一侧便于装车后目视观察，不要被 `XT30PW-M` 或 `GH1.25` 线束遮挡。
