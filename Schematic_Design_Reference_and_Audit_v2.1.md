# RMU 2027 8 芯重装连接器隔离保护模块：画板级原理图参考与门禁复核手册（V2.2 — 20 W 实板同步版）

> **用途**：本手册专为立创 EDA / Altium Designer / KiCad 原理图捕获与实板投产复核而编写。全文所有芯片引脚编号、封装后缀、极限额定值与公式均已与 `./datasheets/` 原厂 PDF 及立创 EDA 实板工程（[BOM_8Pin_Protection_Boards_v2.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_8Pin_Protection_Boards_v2.csv)）逐一核对。  
> **V2.2 实板基线同步说明**：工程已按 **20 W 预留大功率负载** 升级隔离电源至 **`URB2412YMD-20WR3`（12 V / 1.67 A，LCSC `C970759`）**，双板 MCU 实板选用 **`STM32F105RBT6`（LQFP-64，双 Classic CAN 1 Mbps）**，并同步补充了 Module Board（`PCB2` 已完成 4 层布线与复检）的实板位号映射与 Host Board（`PCB1`）20 W 核对要点。

---

## 一、三方门禁交叉复核结论（V2.0 → V2.1 必改 6 项 P0 缺陷）

在 V2.0 架构的基础上，本手册修正了投板前门禁审查发现的 **6 项 P0 级必改硬件漏洞**：

|      编号      | V2.0 原方案隐患                                                                                | 实算/手册依据的致命后果                                                                                                                                                                                                                                                                                                                                                                                                                               | V2.1 原理图强制修正方案                                                                                                                                                                                                                                                        |
| :------------: | :--------------------------------------------------------------------------------------------- | :---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | :----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **P0-1** | `U5`（及可选 `U7`）采用无 `VIO` 引脚的 `TCAN1044ADDFRQ1`，且未显式约束 `STB`/`TXD` | `VCC = 5 V` 时 $V_{IH(\min)} = 0.7 \times V_{CC} = 3.50\text{–}3.85\text{ V} > 3.3\text{ V}$ MCU 输出，TXD 无法可靠拉高释放总线；Pin 8 `STB` 内部上拉浮空即进待机                                                                                                                                                                                                                                                                              | `U5/U12` 改用带 `VIO` 的 **`TCAN1044AVDDFRQ1` / `TCAN1044AVDRBRQ1`**（Pin 5 接 `3.3 V`）；`U7` 若贴装改为 **`TCAN1042HGVDRBRQ1` / `ISO1042DWVR`**；所有 `TCAN` Pin 8 `STB` 加 `10 kΩ` 下拉接地，所有 `TXD` 加 `10 kΩ` 上拉至 `3.3 V` |
| **P0-2** | BOM 缺失三域`5 V` / `3.3 V` 二级电源，且若用 LDO 降压将在 CAN 短路时过热                   | `ISO1042` 正常 `~40 mA`，CAN 短路显性态可达 `73–115 mA`；24 V LDO 耗散超 `3 W` 必热关断拉死裁判主干；12 V 普通 LDO 也达 `0.81 W`                                                                                                                                                                                                                                                                                                           | **域一（车体）**：`24V_CORE → LMR36510ADDAR (5V_SYS) → TLV75533PDBVR (3.3V_SYS)`**域二（隔离）**：`12V_ISO_PRE → TPS7B8250QKVURQ1 (TO-252-5, 5V_ISO)`**域三（模块）**：`12V_MOD_PROT → LMR36510ADDAR (5V_MOD) → TLV75533PDBVR (3.3V_MOD)`         |
| **P0-3** | `TPS26600` 分压 `107k-5.36k-10.0k`（1%）且用 6 W / 2:1 `REM6-2412S/C`                    | 最坏$V_{OVPR(\max)} = 15.28\text{ V} > 14.5\text{ V}$ 烧毁测速模块；`REM6-2412S/C` 在 18 V 掉电；6 W（0.5 A）无余量 | 分压改 **`102 kΩ - 4.75 kΩ - 10.0 kΩ`（0.1%）**（$V_{OV,\text{typ}}=13.89\text{ V}, V_{OV,\max}=14.34\text{ V}, V_{OV,\text{fall,min}}=12.63\text{ V}$）；`U1` 按 20 W 实板升级 **4:1（9–36 V）20 W `URB2412YMD-20WR3`**（1.67 A；10 W 低功耗备选 `REM10-2412SW/C` / `URB2412YMD-10WR3`）；两级限流按 20 W 预留配置（见 3.1 节） |
| **P0-4** | 忽略了实车双线同时反极性挤压（`-28 V` 倒灌进主机 `U2 OUT`）                                | `TPS26600` `OUT-to-RTN` 绝对最小值为 **`-0.3 V`**。`IN=+12 V` 时 `OUT=-28 V` 会击穿主机 `U2` 内部体二极管路径                                                                                                                                                                                                                                                                                                                       | 主机`U2 OUT` 后串接 **`-60 V` P-MOSFET（`DMP6023LE` / `SQJ401EP`）+ `MMBT5551`** 零点阻断级；`12V_ISO_PRE` 加 `SMBJ15A`、`12V_MOD_PROT` 加 `SMBJ13A`；端口加 `10 kΩ/0.25 W` 泄放；模块 `U10 FLT#` **必须悬空**                              |
| **P0-5** | `TPS26630` 缺 `B_FET` 说明与 `PLIM` 误判；`LTC4368-2` 切断电机回生；电容封装错误       | `TPS26630/31` Pin 7 是 **`OVP`**（非 `PLIM`），且单管无防反接；`LTC4368-2`（`-3 mV`）仅 `1.5 A` 回生就断电致电调炸管；`0805` 无 `10 µF/100 V`                                                                                                                                                                                                                                                                                  | 24 V 大电流首选双向**`LTC4368IMS-1#PBF`**（`-50 mV` 允许回生回电池）；≤6 A 若需防反接配 `CSD19537Q3 + BSS138`（`TPS26631` 需 `PGTH` 分压才使能 `2×I_OL`）；`10 µF/100 V` 改为 **`1210` 封装**                                                   |
| **P0-6** | CAN 暴露端口`60.4 Ω 0.5 W` 终端遇到 28 V 跨接必烧；`STM32G0B1` 缺 HSE 晶振                | 28 V 跨接在`120.8 Ω` 终端上单颗耗散 **`3.25 W`**（整端 `6.49 W`）仅拉 `0.464 A` 不触发断路器！HSI 温漂 ±2–3% 易致 1 Mbps CAN 掉线                                                                                                                                                                                                                                                                                                    | 暴露分裂终端升级**`56 Ω 1 W (2512) + 串联 60 V / 100 mA SMD PTC` + `4.7 nF/100 V`**（或 `2×2` `60.4 Ω 2 W` 阵列）；补全 **`16 MHz` (±20 ppm) HSE 晶振**、`PA14` `10 kΩ` 下拉及 **3 深硬件 TX FIFO + 软件环缓**                            |

---

## 二、系统供电树与隔离边界总览

### 2.1 车体侧隔离保护板（Host Board）完整网络结构

```text
[电池端三路独立分流入口]
 ├── 路1: 本体裁判核心网络（直连裁判系统总控，本板不串开关）
 ├── 路2: 24V_CORE ──▶ [SMBJ30CA + 100uF/50V + 10uF/100V] ─┬─▶ [U8: LMR36510ADDAR] ─▶ 5V_SYS ─▶ [U9: TLV75533PDBVR] ─▶ 3.3V_SYS (GND_MAIN)
 │                                                         └─▶ [U1: URB2412YMD-20WR3 (20W/1.67A) 或 10W备选 REM10-2412SW/C]
 │                                                                │ (仅此1路 + U4 ISO1042 跨越 3-4mm 全层隔离带!)
 │                                                                ▼
 │                                                         [12V_ISO_PRE / GND_REF_ISO] (+100uF/25V电解 + 47uF/25V + SMBJ15A)
 │                                                           ├─▶ [U14: TPS7B8250QKVURQ1] ─▶ 5V_ISO ─▶ U4(ISO1042 VCC2)
 │                                                           └─▶ [U2: TPS26600RHFR (私有孤岛 RTN_HOST)] ─▶ [Q_REV: P-MOS反压阻断] ─▶ REF_12V+ / REF_12V-
 └── 路3: 24V_MOT_IN ─▶ [U6A: TPS26630RGET + Q1/Q2 B_FET (或 LTC4368-1)] ─▶ [SMBJ33CA + 10uF/100V 1210] ─▶ MOT_24V+ / MOT_24V-

[车体侧 CAN 链路]
本体裁判 CAN ◀─▶ [U5: TCAN1044AV] ◀─(PB8/PB9)─▶ [U3: STM32F105RBT6 + 16MHz HSE] ◀─(PB12/PB13)─▶ [U4: ISO1042DWVR] ◀─▶ [PESD2CANFD36 + PTC分裂终端] ◀─▶ REF_CAN_H/L
车体主控电机 CAN ◀─▶ [R_BP_H/L 0R直通旁路] ◀─▶ [PESD2CANFD36 + (DNP PTC终端)] ◀─▶ MOT_CAN_H/L
```

### 2.2 模块侧保护小板（Module Board，实板 `PCB2` 已完成 4 层布线，全参考 `GND_REF_ISO`，与机壳全绝缘）

```text
2Pin大电流口 U5 (REF_12V+) ──▶ [D1:SMBJ33CA + C2:10uF/100V] ──▶ [U4: TPS26600RHFR (RTN_MOD, FLT#悬空)] ──▶ 12V_MOD_PROT (+C4:47uF/25V + D2:SMBJ13A)
                                                                                                             ├─▶ 2Pin大电流口 U1 → 后端 12V 负载（最高预留 20W）
                                                                                                             └─▶ [U8: LMR36510ADDAR] ─▶ 5V_MOD ─▶ [U10: TLV75533PDBVR] ─▶ 3.3V_MOD

GH1.25-2P U7 (REF_CAN_H/L) ◀─▶ [D4:PESD2CANFD36 + 背面F1/F2+R14/R17+C26] ◀─▶ [U9: TCAN1042HGVDRBRQ1] ◀─(PB12/PB13)─▶ [U6: STM32F105RBT6 + X1:16MHz] ◀─(PB8/PB9)─▶ [U2: TCAN1044AVDRBRQ1] ◀─▶ [D3 + DNP终端] ◀─▶ U3 (测速模块 CAN)
```

---

## 三、全芯片 PDF 实核逐引脚接线表（100% 对照原厂手册）

### 3.1 12 V 保护开关 `TI TPS26600RHFR`（VQFN-24 `RHF` 封装 — 主机 `U2` 与模块 `U4` [原称 `U10`]）

> 核对手册：[TI_TPS2660_TPS26600RHFR_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/TI_TPS2660_TPS26600RHFR_Datasheet.pdf) 第 4–5 页（`SLVSDG2G`）。
> **红线警告**：`RTN_HOST`（`U2`）与 `RTN_MOD`（`U4`）各自独立成网，**绝对禁止连到 `GND_REF_ISO`**！

|           引脚号           | 引脚名       | 主机侧 `U2` 接线与器件值（20 W 基线）                                                                     | 模块侧 `U4` 接线与器件值（20 W 基线）                                                                    |
| :------------------------: | :----------- | :-------------------------------------------------------------------------------------------------------- | :------------------------------------------------------------------------------------------------------- |
| **1–7, 11, 16, 21** | `N.C`      | 悬空（No Connect，勿走线）                                                                                | 悬空（No Connect，勿走线）                                                                               |
|       **8, 9**       | `IN`       | 接 `12V_ISO_PRE`（旁路电容接 `GND_REF_ISO`：`C2 100 µF/25V` + `C_ISO1 47 µF/25V` + `C_U2_IN 2.2 µF`）    | 接端口 `REF_12V+`（旁路电容接 `GND_REF_ISO`：`C2 10 µF/100V 1210` + `C3 0.1 µF/100V`）                   |
|        **10**        | `UVLO`     | 精密分压链上抽头：`IN — R_H1(102kΩ 0.1%) — UVLO — R_H2(4.75kΩ 0.1%) — OVP`                               | 同左侧：`R6(102 kΩ) — R8(4.75 kΩ) — R10(10.0 kΩ)`（0.1% 25 ppm 0603）                                    |
|        **12**        | `OVP`      | 精密分压链下抽头：`OVP — R_H3(10.0kΩ 0.1%) — RTN_HOST`（典型 13.89 V，最坏 ≤14.34 V）                    | 精密分压链下抽头：`OVP — R10(10.0kΩ 0.1%) — RTN_MOD`                                                     |
|        **13**        | `MODE`     | 直连 `RTN_HOST`（主动限流 + 512 ms 自动重试）                                                             | 直连 `RTN_MOD`（主动限流 + 512 ms 自动重试）                                                             |
|        **14**        | `SHDN#`    | 悬空（内部偏置开启）或经 `100 kΩ` 上拉至 `IN`（**不可接至 GND 域控制**）                                  | 悬空（内部偏置开启）                                                                                     |
|        **15**        | `RTN`      | **网络 `RTN_HOST`**（`R_H3`/`R_ILIM_H`/`C_dVdT_H`/`MODE` 共用，**不接 `GND_REF_ISO`**）                   | **网络 `RTN_MOD`**（`R10`/`R7`/`C8`/`MODE` 共用，**不接 `GND_REF_ISO`**）                                |
|        **17**        | `GND`      | 接 `GND_REF_ISO`                                                                                          | 接 `GND_REF_ISO`                                                                                         |
|        **18**        | `IMON`     | 悬空                                                                                                      | 悬空                                                                                                     |
|        **19**        | `ILIM`     | 实板已修正 `R_ILIM_H = 7.5 kΩ`（**`1.60 A`**，严格低于 `U1` 1.67 A 额定与 OCP） | 实板 `R7 = 7.5 kΩ`（`1.60 A`）；**贴片分级建议：`8.2–12 kΩ`（`1.46–1.00 A`）**（轻载可换回 `30.1 kΩ`） |
|        **20**        | `dVdT`     | `C_dVdT_H = 47 nF / 50V X7R` 接 `RTN_HOST` → ~`4.5 ms` 建立                                               | `C8 = 100 nF / 50V X7R` 接 `RTN_MOD` → ~`9.6 ms` 建立（轻载限流时可用 `220 nF`）                         |
|        **22**        | `FLT#`     | 悬空                                                                                                      | **必须悬空！**（TI `SLVA934A` 警示反极性输入时 `FLT#` 接 MCU 会烧芯片）                                  |
|      **23, 24**      | `OUT`      | 接 `Q_REV` P-MOSFET `Source`（经反压阻断级输出至 `REF_12V+`）                                             | 接 `12V_MOD_PROT`（配 `C4 47 µF/25V 1210` + **`D2 SMBJ13A`** 至 `GND_REF_ISO`）                          |
|       **PAD**       | `PowerPAD` | 3×3 盘中孔焊接至 **`RTN_HOST` 独立散热铜皮**                                                              | 3×3 盘中孔焊接至 **`RTN_MOD` 独立散热铜皮**                                                              |

#### 补充：主机 `U2` 输出端 `-28 V` 反压阻断级接线（`Q_REV` + `Q_N1` + `D1/D2`）

* **`Q_REV`**（`-60 V` P-MOSFET，`DMP6023LE-13`, SOT-223）：
  * `Source (Pin 3)` → `U2 OUT (Pin 23, 24)`（兼配 `C_U2_OUT 0.1 µF/100V` 到 `GND_REF_ISO`）；
  * `Drain (Pin 2, 4)` → 端口 **`REF_12V+`**（同时在 `REF_12V+` 到 `GND_REF_ISO` 接 `D_H_OUT SMBJ33CA`、`C_H_OUT 10 µF/100V 1210` 与 **`R_BLEED 10 kΩ / 1206` 泄放电阻**）；
  * `Gate (Pin 1)` 与 `Source (Pin 3)` 间并联 `R_GS` + `DZ1 (BZT52C15, 15 V 稳压管，阴极接 S、阳极接 G)`；
* **`Q_N1`**（`MMBT5551` NPN）+ **`D1/D2`**（`1N4148W`）：
  * `Collector (Pin 3)` 经 `R_GC = 10 kΩ` 接 `Q_REV Gate`；`Emitter (Pin 2)` 接 `GND_REF_ISO`；
  * `Base (Pin 1)` 经 `R_BPU = 47 kΩ` 上拉至 `12V_ISO_PRE`、经 `R_BPD = 24.9 kΩ` 下拉至 `GND_REF_ISO`，并配反压钳位二极管 **`D2 (1N4148W, A→GND_REF_ISO, K→Base)`** 保护发射结不被拖负超 `-6 V`；同时从 `Base` 串 **`R_SEN = 10 kΩ (1206)` + `D1 (1N4148W, A→R_SEN, K→REF_12V+)`** 检测输出负压；`R_GS = 100 kΩ` 跨接 `Q_REV S–G`。
  * **已实算闭环验证**：冷启动（`REF_12V+=0 V`）时基极余流 `~177 µA`、仅需 `I_C≈107 µA`，全温域可靠饱和导通不卡线性区；正常 20 W（1.67 A）下 `V_GS = -10.9 V`、导通耗散仅 `0.06 W`；`-28 V` 反灌时 `D1` 经 `10 kΩ` 拉走 `2.66 mA` 瞬间彻底关断 `Q_REV`，且 `R_SEN` 功耗仅 `0.071 W`！
  * **Host 侧 20 W 输出接口**：已同步拆分为 **`J_12V_OUT (XT30UPB-M, 15 A, Pin1=-GND_REF_ISO, Pin2=+REF_12V+)`** + **`U7 (GH1.25-2P卧贴, Pin1=CANL, Pin2=CANH)`**，与 Module Board 脚位号完全统一。

---

### 3.2 隔离 12 V DC-DC 模块 `U1`（实板 20 W 4:1 `URB2412YMD-20WR3` — 注意与 10 W 封装引脚不同！）

> 核对手册：金升阳 `URB2412YMD-20WR3`（20 W 4:1，LCSC `C970759`，额定 `12 V / 1.67 A`，最大容性负载 `1600 µF`，OCP ≥ 110%）；10 W 备选 [Mornsun URB_YMD-10WR3](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/Mornsun_URB_YMD_10WR3_Datasheet.pdf) 第 6 页、[RECOM REM10](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/RECOM_REM10_10W_LowCap_Isolated_DCDC_Datasheet.pdf) 第 6 页。

| 信号网络 | **实板首选：`金升阳 URB2412YMD-20WR3` (20 W, `C970759`)** | 10 W 备选：`金升阳 URB2412YMD-10WR3` | 10 W 低容备选：`RECOM REM10-2412SW/C` (12 pF) |
| :--- | :--- | :--- | :--- |
| **`24V_CORE` (输入正)** | **Pin 3 (`Vin`)**（配 `C1 100 µF/50V` + `10 µF` + `2.2 µF`） | Pin 2 (`Vin`) | Pin 1 (`+Vin`) |
| **`GND_MAIN` (输入负)** | **Pin 2 (`GND`)** | Pin 1 (`GND`) | Pin 23, 24 (`-Vin`) |
| **`12V_ISO_PRE` (输出正)** | **Pin 4 (`+Vo`)**（配 `C2 100 µF/25V` + `47 µF/25V` + `SMBJ15A`） | Pin 3 (`+Vo`) | Pin 13 (`+Vout`) |
| **`GND_REF_ISO` (输出负)** | **Pin 6 (`0V`)** | Pin 5 (`0V`) | Pin 12 (`-Vout`) |
| **控制 / 空脚** | **Pin 1 (`Ctrl`) 悬空使能、Pin 5 (`Trim`) 悬空** | Pin 4 (`No Pin`)、Pin 6 (`Ctrl`) 悬空 | 其余无插针，原副边留 ≥ 8 mm 净空 |

---

### 3.3 双 CAN 网关 MCU（实板 `STM32F105RBT6` LQFP-64，备选 `STM32G0B1CBT6` LQFP-48）

> **实板基线（Host `U3` & Module `U6`）**：立创工程两块板均已采用 **`ST STM32F105RBT6`（LQFP-64，LCSC `C8349`，内置双 Classic CAN `bxCAN1` + `bxCAN2` 1 Mbps）**，外接 **`16.000 MHz` (±20 ppm) 晶振**（`X322516MLB4SI`, `C13738` + `2 × 12 pF`）与 **`Molex 53261-0471`** 4Pin SWD 接口。

| `STM32F105RBT6` (LQFP-64) 引脚 | 引脚名 | 实板连接网络与外围器件 | 备注 |
| :---: | :--- | :--- | :--- |
| **1, 13, 19, 32, 48, 64** | `VBAT`, `VDDA`, `VDD_1–4` | 全接本地 `3.3V`（每组配 `100 nF` 去耦 + `4.7 µF` 储能） | Host 接 `3.3V_SYS`，Module 接 `3.3V_MOD` |
| **12, 18, 31, 47, 63** | `VSSA`, `VSS_1–4` | 全接本地 `GND` | Host 接 `GND_MAIN`，Module 接 `GND_REF_ISO` |
| **5, 6** | `PD0-OSC_IN`, `PD1-OSC_OUT` | 接 **`16.000 MHz`** 晶振 + `2 × 12 pF` 负载电容 | 保证 1 Mbps bxCAN 精确采样（无温漂掉线） |
| **7** | `NRST` | 接 `100 nF` 电容至本地 `GND` | 复位去耦 |
| **33, 34** | `PB12`, `PB13` | **`PB12 = CAN2_RX`**（串 `22 Ω`）、**`PB13 = CAN2_TX`**（`10 kΩ` 上拉） | Host 接 `U4 (ISO1042)`；Module 接 `U9 (TCAN1042HGV)` |
| **61, 62** | `PB8`, `PB9` | **`PB8 = CAN1_RX`**（Remap1，串 `22 Ω`）、**`PB9 = CAN1_TX`**（`10 kΩ` 上拉） | Host 接 `U5 (TCAN1044AV)`；Module 接 `U2 (TCAN1044AV)` |
| **46, 49** | `PA13`, `PA14` | `PA13 = SWDIO`，`PA14 = SWCLK` → `J_SWD` / `CN1` (`53261-0471`) | SWD 烧录调试口 |
| **60** | `BOOT0` | 经 **`10 kΩ` 下拉至本地 `GND`** | 确保上电固定从主 Flash 启动 |

*(备选 `STM32G0B1CBT6` LQFP-48 核对信息仍保留如下，便于后续 FDCAN 演进参考：)*

> 核对手册：[ST_STM32G0B1xB_xC_xE_Datasheet.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/datasheets/ST_STM32G0B1xB_xC_xE_Datasheet.pdf) 第 38 页图 5 及表 12–18；[ST_MB1360_NUCLEO-G0B1RE_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/ST_MB1360_NUCLEO-G0B1RE_Schematic.pdf) 第 3 页。
> *(注：主机 `U3` 电源/地全部接 `3.3V_SYS / GND_MAIN`；模块 `U13` 电源/地全部接 `3.3V_MOD / GND_REF_ISO`。)*

|   LQFP-48 引脚   | 引脚名                          | 连接网络与外围器件                                                                        | 备注（已对照 Figure 5 实核）                                          |
| :--------------: | :------------------------------ | :---------------------------------------------------------------------------------------- | :-------------------------------------------------------------------- |
|   **4**   | `VBAT`                        | 接`3.3V`                                                                                | 主控供电（`100 nF` 去耦）                                           |
|   **5**   | `VREF+`                       | 接`3.3V`                                                                                | 并联`100 nF + 1 µF` 至 `VSS`                                     |
|   **6**   | `VDD/VDDA`                    | 接`3.3V`                                                                                | 紧贴脚放`100 nF + 4.7 µF` 至 Pin 7 `VSS/VSSA`                    |
|   **7**   | `VSS/VSSA`                    | 接本地`GND`                                                                             | （GP 版`_CxT` 仅此 1 对主电源地，Pin 30/31 为 `PC6/PC7`）         |
|  **8, 9**  | `PF0-OSC_IN`, `PF1-OSC_OUT` | 接**`16.000 MHz` (±20 ppm)** 晶振 + 匹配负载电容（典型 `10–15 pF`）至 `GND` | **强制必贴**！保障 1 Mbps CAN 精确采样                          |
|   **10**   | `PF2-NRST`                    | 接**`100 nF`** 电容至 `GND` + 复位测试点                                        | 芯片内置弱上拉，可选外加`10 kΩ` 上拉                               |
| **24, 25** | `PB12`, `PB13`              | `AF3`: **`PB12 = FDCAN2_RX`**，**`PB13 = FDCAN2_TX`**                   | 主机接`U4 (ISO1042)`；模块接 `U11 (TCAN1042HGV)`                  |
| **47, 48** | `PB8`, `PB9`                | `AF3`: **`PB8 = FDCAN1_RX`**，**`PB9 = FDCAN1_TX`**                     | 主机接`U5 (TCAN1044AV)`；模块接 `U12 (TCAN1044AV)`                |
| **35, 36** | `PA13`, `PA14-BOOT0`        | `PA13 = SWDIO`，`PA14 = SWCLK` + **`10 kΩ` 下拉至 `GND`**                  | **严禁上拉 `PA14`**，防止 `nBOOT_SEL=0` 时卡死在 Bootloader |
| **33, 34** | `PA11`, `PA12`              | 可留作可选`USB_DM / USB_DP` 调试口或悬空                                                | 设`Input/Analog` 或备用 DFU                                         |

---

### 3.4 CAN 收发器与 ESD（`ISO1042DWVR`、`TCAN1042HGVDRBRQ1`、`TCAN1044AVDDFRQ1/DRBRQ1`、`ESD2CANFD36DBZRQ1`）

> 核对手册：`ISO1042` 第 4 页、`TCAN1042H` 第 5 页、`TCAN1044A` 第 3 页、`ESD2CANFD36-Q1` 第 3 页。

|     引脚     | `U4: ISO1042DWVR` (SOIC-8 宽体)                                   | `U11/U7: TCAN1042HGVDRBRQ1` (VSON-8)                                       | `U5/U12: TCAN1044AVDDFRQ1 / DRBRQ1` (SOT-23-8 / VSON-8)                    |
| :-----------: | :------------------------------------------------------------------ | :--------------------------------------------------------------------------- | :--------------------------------------------------------------------------- |
|  **1**  | `VCC1` → **`3.3V_SYS`** (`100 nF + 1 µF` 至 `GND1`) | `TXD` → MCU TX + **`10 kΩ` 上拉至 `VIO`**                      | `TXD` → MCU TX + **`10 kΩ` 上拉至 `VIO`**                      |
|  **2**  | `TXD` → MCU TX + **`10 kΩ` 上拉至 `3.3V_SYS`**        | `GND` → 本地地（`U11` 接 `GND_REF_ISO`）                              | `GND` → 本地地                                                            |
|  **3**  | `RXD` → 串 `22 Ω` 至 MCU RX                                   | `VCC` → **`5 V`**（`100 nF + 10 µF` 至本地 `GND`）           | `VCC` → **`5 V`**（`100 nF + 10 µF` 至本地 `GND`）           |
|  **4**  | `GND1` → **`GND_MAIN`**                                  | `RXD` → 串 `22 Ω` 至 MCU RX                                            | `RXD` → 串 `22 Ω` 至 MCU RX                                            |
|  **5**  | `GND2` → **`GND_REF_ISO`**                               | **`VIO`** → **`3.3 V`**（`100 nF` 至本地 `GND`）        | **`VIO`** → **`3.3 V`**（必须选带 `V` 后缀芯片！）        |
|  **6**  | `CANL` → 接 CAN_L 保护/终端网络                                  | `CANL` → 接 CAN_L 保护/终端网络                                           | `CANL` → 接 CAN_L 保护/终端网络                                           |
|  **7**  | `CANH` → 接 CAN_H 保护/终端网络                                  | `CANH` → 接 CAN_H 保护/终端网络                                           | `CANH` → 接 CAN_H 保护/终端网络                                           |
|  **8**  | `VCC2` → **`5V_ISO`**（`100 nF + 10 µF` 至 `GND2`） | **`STB`** → **`10 kΩ` 下拉至本地 `GND`**（退出默认待机） | **`STB`** → **`10 kΩ` 下拉至本地 `GND`**（退出默认待机） |
| **PAD** | （SOIC-8 无底部焊盘，**底部开隔离净空**）                     | VSON-8 底部焊盘接本地`GND`                                                 | DDF 无焊盘 / DRB 底部焊盘接本地`GND`                                       |

* **`ESD2CANFD36DBZRQ1`（SOT-23-3）**：`Pin 1 = CANH`，`Pin 2 = CANL`，`Pin 3 = 本段局部地`（紧贴连接器引脚放置）。

---

### 3.5 三域二级稳压芯片（`LMR36510ADDAR`、`TPS7B8250QKVURQ1/DGN`、`TLV75533PDBVR`）

> 核对手册：`LMR36510` 第 4、16–17 页；`TPS7B82-Q1` 第 3 页；`TLV755P` 第 3 页。

1. **`U8 / U15: TI LMR36510ADDAR`（HSOIC-8 `DDA`，400 kHz，`VIN = 24V_CORE` 或 `12V_MOD_PROT` → `5 V`）**：
   * `Pin 1 (PGND)`：接本地 `GND`；**底部 `Thermal Pad` 直接焊至 `GND` 大铜皮**（电气+散热）；
   * `Pin 2 (VIN)`：接输入电源（紧贴放置 `2.2 µF/50V` + `220 nF/50V` X7R 至 `PGND`）；
   * `Pin 3 (EN)`：直接连 `Pin 2 (VIN)`（严禁悬空！）；
   * `Pin 4 (PG)`：不用可悬空；
   * `Pin 5 (FB)`：`VOUT — RFBT (100 kΩ 1%) — FB — RFBB (24.9 kΩ 1%) — PGND` → 精确 **`5.016 V`**；
   * `Pin 6 (VCC)`：接 `1 µF / 16 V` X7R 电容至 `PGND`（内部 5 V LDO 旁路，勿外接负载）；
   * `Pin 7 (BOOT)`：接 `0.1 µF / 16–25 V` X7R 电容至 `Pin 8 (SW)`；
   * `Pin 8 (SW)`：接 **`22 µH`（Isat ≥ 2 A 屏蔽功率电感）** 至 `5 V` 输出，输出电容 **`2 × 22 µF / 16–25 V X7R (0805/1206)`**。
2. **`U14: TI TPS7B8250QKVURQ1`（TO-252-5 `KVU`，用于 `12V_ISO_PRE → 5V_ISO`）**：
   * `Pin 1 (IN)` → `12V_ISO_PRE`（配 `10 µF/35V`）；`Pin 2 (EN)` → 直接连 `Pin 1 (IN)`；`Pin 3 (GND) & TAB` → `GND_REF_ISO` 大面积铜皮散热；`Pin 4 (DNC)` → 接地或悬空；`Pin 5 (OUT)` → **`5V_ISO`**（配 `10 µF/16V` X7R）。
   * *(若选用 `TPS7B8250QDGNRQ1` HVSSOP-8：`Pin 1=IN, Pin 2=EN, Pin 3/7=NC, Pin 4/5/6 & PAD=GND_REF_ISO, Pin 8=OUT`。)*
3. **`U9 / U16: TI TLV75533PDBVR`（SOT-23-5 `DBV`，`5 V → 3.3 V`）**：
   * `Pin 1 (IN)` → `5 V`（`1 µF` 至 `GND`）；`Pin 2 (GND)` → 本地 `GND`；`Pin 3 (EN)` → 连 `Pin 1 (IN)`；`Pin 4 (NC)` → 悬空；`Pin 5 (OUT)` → **`3.3 V`**（`1 µF–10 µF` X5R/X7R 至 `GND`）。

---

### 3.6 24 V 动力保护 `TI TPS26630RGET` / `TPS26631RGET`（≤ 6 A）与 `ADI LTC4368IMS-1#PBF`（15–25 A+）

> 核对手册：`TPS2663` 第 3–4、21 页 & `SLVUBI8A` 第 16–18 页；`LTC4368` 第 2、7、10 页。

1. **`U6 方案 A（≤ 6 A）：`TPS26630RGET`或`TPS26631RGET`（VQFN-24 `RGE`）**：
   * `Pin 1, 2 (IN)`：若配外置防反接 `B_FET`（`Q1 = CSD19537Q3`, `Q2 = BSS138`），接 `Q1 Drain`；若免除 `B_FET`（允许电机回生回充），直接与 `Pin 5 (IN_SYS)` 短接。
   * `Pin 3 (B_GATE)` / `Pin 4 (DRV)` / `Pin 5 (IN_SYS)`：按 `EVM_TPS26630_BFET_Schematic.png` 接 `Q1/Q2`（`B_GATE → Q1 Gate & Q2 Drain`, `DRV → Q2 Gate`, `IN_SYS → Battery+ & Q1 Source & Q2 Source`）；不用 `B_FET` 时 `B_GATE`/`DRV` 悬空。
   * `Pin 6 (UVLO)`、`Pin 7 (OVP)`：实板采用 **`IN_SYS — R_A1(360 kΩ) — UVLO — R_A2(12.1 kΩ) — OVP — R_A3(15.0 kΩ) — GND_MAIN`**（实算 `UV_rise = 17.14 V`, `OV_rise = 30.97 V`；同效原参考组 `240 kΩ - 8.06 kΩ - 10.0 kΩ`）。
   * `Pin 8 (GND)` & `PowerPAD` → `GND_MAIN`；`Pin 9 (dVdT)` → `47 nF/50V` 至 `GND_MAIN`；`Pin 10 (ILIM)` → `3.01 kΩ` (6.0 A) 至 `GND_MAIN`；`Pin 11 (MODE)` → **`GND_MAIN`**（自动重试）；`Pin 12 (SHDN#)` → `100 kΩ` 上拉至 `IN_SYS`（或连 `UVLO`）；`Pin 13 (IMON)`/`Pin 14 (FLT#)`/`Pin 16 (PGOOD)` → 不用悬空；
   * `Pin 15 (PGTH)`：**若用 `TPS26630` 可接 `GND_MAIN`；若用 `TPS26631` 必须接 `OUT — 100 kΩ — PGTH — 10.0 kΩ — GND_MAIN` 才使能 `2× I_OL` 脉冲支持**！
   * `Pin 17, 18 (OUT)` → `MOT_24V+`（配 `SMBJ33CA` + `10 µF/100V 1210`）；`Pin 19–24` → `N.C`。
2. **`U6 方案 B（15–25 A+）：`ADI LTC4368IMS-1#PBF`（MSOP-10，双向 `-50 mV` 允许急刹回生）**：
   * `Pin 1 (VIN)` → 电池 `24V_MOT_IN`（兼接 `M1 Drain`，配 `SMBJ33CA` + `1 µF/100V`）；
   * `Pin 2 (UV)` → `VIN — 309 kΩ — UV — 10.0 kΩ — GND_MAIN`（`UV_fall=15.95 V, UV_rise=16.75 V`）；
   * `Pin 3 (OV)` → `VIN — 604 kΩ — OV — 10.0 kΩ — GND_MAIN`（`OV_rise=30.70 V, OV_fall=29.16 V`）；
   * `Pin 4 (RETRY)` → **`0.22 µF / 50V X7R` 接 `GND_MAIN`**（约 `1.21 s` 冷却重试，**严禁接地**）；
   * `Pin 5 (GND)` → `GND_MAIN`；
   * `Pin 6 (SHDN#)` → `100 kΩ` 上拉至 `VIN`（或用与 `UV` 同阶 4 电阻串）；
   * `Pin 7 (FAULT#)` → 上拉测试点或悬空；
   * `Pin 8 (VOUT)` / `Pin 9 (SENSE)` → **开尔文四线法**跨接于 **`R_SENSE = 2.0 mΩ (1%, 2512, ≥3 W)`** 两端（`SENSE` 接 `M2 Drain`，`VOUT` 接 `MOT_24V+`；`+50 mV / -50 mV` 对应 `±25 A` 跳闸，配 `100 µF` 级以上输出电容并注意 `VOUT` 不直接热插拔 `>24 V` 反充源）；
   * `Pin 10 (GATE)` → `22 kΩ + 10 nF` 串联接至 `GND` 作浪涌斜率控制（按 `LTC4368_Typical_Schematic.png`），直连背靠背共源 **`80 V–100 V` N-MOSFET（`BSC026N08NS5` / `BSC040N10NS5` / `CSD19537Q3`）** 栅极（`M1 Source` 接 `M2 Source`）。

---

## 四、CAN 四段物理层端接、PTC 终端与固件核对清单

### 4.1 四段独立 CAN 物理网段端接表

| 物理段                      | 本套件端接位置            | 贴装规范                                                                | 终端电路结构                                                                                          |
| :-------------------------- | :------------------------ | :---------------------------------------------------------------------- | :---------------------------------------------------------------------------------------------------- |
| **① 本体裁判主干**   | 车体板`U5` 外侧         | **默认 `DNP` 不贴**（除非板卡处于主干最末端）                   | 仅留空焊盘                                                                                            |
| **② 8 芯隔离支路**   | 车体 `U4` & 模块 `U9` *(原 `U11`)* | **两端全部必须贴装**                                              | **实板 `51 Ω 1 W (2512) + 串联 1812L005/90QR (90 V / 50 mA) PTC`** ×2 + 中点 `4.7 nF/100V` 到 `GND_REF_ISO` *(注：PTC 冷阻 ~7–10 Ω，串 `51 Ω` 恰好凑出单臂 ~60 Ω)* |
| **③ 模块内测速短桩** | 模块 `U2` *(原 `U12`)* 外侧        | **默认 `DNP` 预留焊盘**（实测测速模块不带 120 Ω 时贴装）          | `60.4 Ω 0.5W (1206)` ×2 + `4.7 nF/100V` 到 `GND_REF_ISO`                                             |
| **④ 电机控制 CAN**   | 车体 `MOT_CAN` 口                  | 主控已带终端则 **`DNP` 不贴**；若为终端点则贴 PTC 分裂终端        | `51 Ω 1 W (2512) + 1812L005/90QR PTC` ×2 + `4.7 nF/100V` 到 `GND_MAIN`                        |

### 4.2 `STM32G0B1CBT6` 双 FDCAN 网关固件必查 5 点

1. **时钟配置**：启用 `16 MHz` HSE（无 PLL 或 PLLQ = `64 MHz`），设 `Classic CAN 1 Mbps` 采样点 `80%–81.25%`（16 MHz 直分频：`Prescaler=1, TSEG1=12, TSEG2=3, SJW=2` → `81.25%`）。
2. **纯 FIFO 模式防翻转**：`TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION`，禁止混用 Tx Buffer 与 FIFO（规避 ST 勘误 `ES0548`）。
3. **软件环形缓冲队列**：每路 FDCAN 硬件 TX FIFO 仅固定 **3 槽**！必须在 `RX FIFO0` 中断立刻收包入 `32–64 帧` 软件队列，由 `TX FIFO Empty / Complete` 中断异步泵出。
4. **全语义透传**：透传保留 `StdId/ExtId`、`IdType`、`RTR`、`DLC (0–8)` 与载荷，按方向做可控过滤或双向透传防回环。
5. **独立故障隔离与自恢复**：支路 `FDCAN2` 进 `Bus-Off`（`PSR.BO=1`）或 `Error-Passive`（无 ACK）时，只针对 `FDCAN2` 置位 `5 ms` 发送超时取消（`TXBCR`）、清空积压过时命令并周期清除 `CCCR.INIT = 0` 尝试 `129×11` 隐性位恢复；**主干 `FDCAN1` 保持正常收发与硬件 ACK 在线**。

---

## 五、直接打开对照画板的本地原厂原理图与文件索引

* **TPS26600 参考电路图**：[EVM_TPS26600_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_TPS26600_Schematic.png)（原文档：[TI_SLVUAV3A_TPS26600-02EVM_Schematic_and_Layout.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLVUAV3A_TPS26600-02EVM_Schematic_and_Layout.pdf)）
* **TPS26630/31 + 外接 `B_FET` 参考图**：[EVM_TPS26630_BFET_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_TPS26630_BFET_Schematic.png)（原文档：[TI_SLVUBI8A_TPS26630-33EVM_Schematic_and_Layout.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLVUBI8A_TPS26630-33EVM_Schematic_and_Layout.pdf)）
* **ISO1042DWV 隔离 CAN + 分裂终端 + ESD 参考图**：[EVM_ISO1042DWV_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_ISO1042DWV_Schematic.png)（原文档：[TI_SLLU293_ISO1042DWVEVM_8Pin_SOIC_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLLU293_ISO1042DWVEVM_8Pin_SOIC_Schematic.pdf)）
* **TCAN1042/1044 `VIO` & `STB` 参考图**：[EVM_TCAN1042_Generic_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/EVM_TCAN1042_Generic_Schematic.png)（原文档：[TI_SLLU234_TCAN_Generic_EVM_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/TI_SLLU234_TCAN_Generic_EVM_Schematic.pdf)）
* **LTC4368 典型电路与开源 KiCad 原理图**：[LTC4368_Typical_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/LTC4368_Typical_Schematic.png) ｜ [pan-cutoff.kicad_sch](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/pan-cutoff.kicad_sch) ｜ [pan-cutoff.svg](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/opensource_ltc4368_gyropup/pan-cutoff.svg)
* **LMR36510 65 V 1 A 降压 5 V 参考图**：[LMR36510_5V_Buck_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/LMR36510_5V_Buck_Schematic.png)
* **STM32G0B1 官方核心板时钟/SWD/复位参考**：[ST_MB1360_Nucleo_G0B1_Sheet3.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/ST_MB1360_Nucleo_G0B1_Sheet3.png)（原文档：[ST_MB1360_NUCLEO-G0B1RE_Schematic.pdf](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/ST_MB1360_NUCLEO-G0B1RE_Schematic.pdf)）
* **隔离 DC-DC 封装引脚对比**：[RECOM_REM10_Pinning_C_and_A.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/RECOM_REM10_Pinning_C_and_A.png) ｜ [Mornsun_URB2412YMD_10WR3_Pinout_Footprint.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/reference_schematics/extracted_png/Mornsun_URB2412YMD_10WR3_Pinout_Footprint.png)

---

## 六、增补板卡：电机 CAN 通用转发板（Sheet 4 Rev2）逐脚接线、固件修复与备料余量核对

> **配套图纸与 BOM**：[Sheet4_Motor_CAN_Repeater_Clean_Schematic.png](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/schematics_ready_to_copy/Sheet4_Motor_CAN_Repeater_Clean_Schematic.png) ｜ [BOM_Sheet4_Motor_CAN_Repeater.csv](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/BOM_Sheet4_Motor_CAN_Repeater.csv)

### 6.1 电源级（复用 Host Board 区 1 + XT30PW-M + 双电源灯）

| 器件 / 网络 | 引脚 / 连接定义 | 规格与说明 |
| :--- | :--- | :--- |
| **`J_PWR` (`XT30PW-M`, `C53373776`)** | **`Pin 2 (+)`** → `F_PWR`；**`Pin 1 (-)`** → `GND_MAIN`；`Pin 3/4` 固定耳 → `NC` | 卧贴公头，兼容 7–30 V（12 V / 24 V 安全侧输入）；已在立创 EDA `XT30PW-M` 符号核对 **`Pin 1 = -`、`Pin 2 = +`** |
| **`F_PWR` (`C3646890`)** | 串接于 `J_PWR Pin 2 (+)` 与 `VIN_IN` 之间 | `F1210` 封装 `60 V / 0.25 A` 保持（`SMD1210-025-60V` / 等效 `1210L025/60AR`） |
| **`D1` (`SMBJ33CA`, `C78420`)** | 跨接 `VIN_IN` 与 `GND_MAIN`（置于 `D_REV` 前端） | `V_RWM = 33 V`，`V_C(max) = 53.3 V @ 11.3 A`（10/1000 µs），在 `D_REV` 前吸收正负浪涌 |
| **`D_REV` (`SK310`, `C138941`)** | 阳极接 `VIN_IN`、阴极接 `VIN_PROT` | `100 V / 3 A` SMA (`DO-214AC`) 肖特基防反接（若确保绝不反接且省去 `F_PWR`，可退化为与 Host 区 1 完全相同的直连结构） |
| **`U1` (`LMR36510ADDAR`, `C1858393`)** | `1=PGND, 2=VIN, 3=EN(接VIN), 4=PG(NC), 5=FB, 6=VCC, 7=BOOT, 8=SW, EP=GND_MAIN` | `VIN_PROT` 配 `C2(10µF/100V C576517)`+`C3(100nF/100V C113803)`+`C18(2.2µF/100V C913599)`+`C20(220nF/100V C599887)`；`BOOT-SW` 接 `C23(100nF/50V)`；`VCC` 接 `C25(1µF/25V C5673)`；`SW` 经 `L1(22µH SWPA6045S220MT, 1.8A额定/2.2A饱和)` 出 `5V_MOT`（`2×22µF/25V`）；`FB` 接 `R13(100kΩ)`/`R16(24.9kΩ)` → `5.016 V` |
| **`U2` (`TLV75533PDBVR`, `C404027`)** | `1=IN(5V_MOT + C27 1µF), 2=GND, 3=EN(接IN), 4=NC, 5=OUT(3.3V_MOT)` | 输出接 `C28(1µF)` + `C29(10µF)` 至 `GND_MAIN` |
| **`LED_5V` / `LED_3V3`** | `5V_MOT`→`R_L5(1kΩ C21190)`→`LED_5V(蓝 C2986058)`→`GND`；`3.3V_MOT`→`R_L3(1kΩ)`→`LED_3V3(黄绿 C2289)`→`GND` | `5V_MOT` 配蓝灯（Vf≈3.1V → ~1.9 mA）、`3.3V_MOT` 配低 Vf 黄绿灯（Vf≈2.1V → ~1.2 mA），3.3 V 下也能亮度充足 |

### 6.2 MCU（`U3: STM32F105RBT6`）与诊断灯接线

* **电源与去耦**：`VBAT(1)`、`VDD_1..4(19,32,48,64)` → `3.3V_MOT`（`C_VDD1..4 + C_VBAT` 共 `5×100 nF C14663` + `C_VDD_BULK 4.7 µF C69335`）；`VDDA(13)` → `3.3V_MOT`（独立 `C_VDDA1 1 µF C5673` + `C_VDDA2 10 nF C57112` 至 `VSSA(12)`）；`VSSA(12)`、`VSS_1..4(18,31,47,63)` → `GND_MAIN`。
* **时钟、复位与启动**：`PD0-OSC_IN(5)` / `PD1-OSC_OUT(6)` 接 `X1 (X322516MLB4SI, 16 MHz, 9 pF)` Pin 1/3 + `C12/C13 (12 pF)`，`X1` Pin 2/4 接地；`NRST(7)` 接 `C_RST (100 nF)` + 测试焊盘 `TP_NRST`；`BOOT0(60)` 经 `10 kΩ` 下拉至 `GND_MAIN`。
* **CAN、SWD 与 LED**：`PB13(34)=CAN2_TX`、`PB12(33)=CAN2_RX`（接暴露侧 `U4`）；`PB9(62)=CAN1_TX`、`PB8(61)=CAN1_RX`（接安全侧 `U5`）；`PA13(46)/PA14(49)` 接 `J_SWD (53261-0471)`；`PC0(8)→R_LSYS(1kΩ)→LED_SYS(黄 C72038)`、`PC1(9)→R_LC1(1kΩ)→LED_CAN1(黄绿 C2289)`、`PC2(10)→R_LC2(1kΩ)→LED_CAN2(红 C2286)`（均为 Vf≤2.4 V 高亮管芯，3.3 V 直驱电流 ≥1.2 mA）。（注：Host 原主控板 EasyEDA 实板位号为 `U9`，Module 板为 `U6`，本板为 `U3`，前文部分方案文字沿用旧位号 `U3`，以 BOM 与原理图为准。）

### 6.3 暴露侧 `U4`（`TCAN1042HGVDRBRQ1`）与安全侧 `U5`（`TCAN1044AVDRBRQ1`）

* 两颗均锁定 **VSON-8 `DRB` 封装（3×3 mm）**，底部散热焊盘接 `GND_MAIN`：`1=TXD`（`10 kΩ` 上拉至 `3.3V_MOT`）、`2=GND`、`3=VCC`（`5V_MOT` + `100 nF` + `10 µF`）、`4=RXD`（串 `22 Ω` 至 MCU）、`5=VIO`（`3.3V_MOT` + `100 nF`）、`6=CANL`、`7=CANH`、`8=STB`（`10 kΩ` 下拉至 `GND_MAIN`）。
* **暴露口 `J_EXT`（`GH1.25-2P` 卧贴，丝印标红）**：Pin 2 = `EXT_CAN_H`（接 RMU 8 芯头 Pin 7）、Pin 1 = `EXT_CAN_L`（接 RMU 8 芯头 Pin 8），Pin 3/4 固定焊耳 `NC`；配 `D4 (PESD2CANFD36LT-QR)` 与必贴 PTC 分裂终端（`F1/F2 1812L005/90QR` + `R14/R17 51 Ω 2 W RC2512FK-7W51RL C326579` + `C26 4.7 nF/100 V`；注：25.2 V 单故障最坏瞬时每颗约 3 W 直到 50 mA PPTC 在约 0.1–0.2 s 动作跳闸，2 W 2512 抗脉冲远优于 1 W，仅台架常测可复用库存 `51 Ω 1 W C41977`）。
* **安全口 `J_SAFE`（`GH1.25-2P` 卧贴）**：Pin 2 = `SAFE_CAN_H`、Pin 1 = `SAFE_CAN_L`，Pin 3/4 固定焊耳 `NC`；配 `D3 (PESD2CANFD36LT-QR)` 与预留 `R_TS1/R_TS2 (60.4 Ω)` + `C_TS (4.7 nF)`（默认 `DNP`）。
* **选型备胎提示**：若立创商城 `TCAN1042HGVDRBRQ1` (`C2671243`) 库存紧张，可直接采用 pin-to-pin 兼容的 **`TCAN1042HVDRBRQ1` / `TCAN1042HVDRBTQ1`**（±70 V 带 `VIO`，2 Mbps Classic CAN 完全够用）。

### 6.4 现有采购余料复用与 2 块板补买核对表（基于 `BOM261127000450` 与精确订单 C 编码）

> 以下按 **原订单购买数 −（Host Board + Module Board 按 BOM 精确编码已用数）** 核销余量，用于制作 **2 块 Sheet 4 小板**（共 68 颗贴装器件/板；注：`XT30PW-M` 与 `GH1.25-2P` 实验室常备，不列入新购清单）。

| 分类 | 物料 / 规格 | 对应立创 C 编码 | 原单已购 / 已用 / **余量** | **2 板共需** | 处理结论 |
| :--- | :--- | :--- | :---: | :---: | :--- |
| **必买芯片** | `STM32F105RBT6` | `C8349` | 2 / 2 / **0** | **2** | **新买 2 颗** |
| **必买芯片** | `LMR36510ADDAR` | `C1858393` | 2 / 2 / **0** | **2** | **新买 2 颗** |
| **必买芯片** | `TCAN1044AVDRBRQ1` | `C3234119` | 1 / 1 / **0** | **2** | **新买 2 颗** |
| **必买芯片** | `TCAN1042HGVDRBRQ1` | `C2671243` | 1 / 1 / **0** | **2** | **新买 2 颗**（缺货换 `TCAN1042HVDRBRQ1`） |
| **补足数量** | `10 µF / 100 V` (1210) | `C576517` | 8 / 7 / **1** | **2** | **至少补买 1 颗**（推荐买 2–4 颗备余） |
| **升耐压/新增** | `SK310` (`100 V/3 A SMA` 肖特基) | `C138941` | 0 / 0 / **0** | **2** | **新买 2 颗** |
| **升耐压/新增** | `SMD1210-025-60V` (`1210 60V/0.25A`) | `C3646890` | 0 / 0 / **0** | **2** | **新买 2 颗** |
| **升耐压/新增** | `2.2 µF / 100 V` (`1206 X7R GRM31...`) | `C913599` *(原单C125847为50V)* | 10 / 0 / **10 (50V)** *(若按同值替换)* | **2** | **新买 2 颗 100 V**（50V 不覆盖瞬态裕量） |
| **升耐压/新增** | `220 nF / 100 V` (`0805 X7R C0805C...`) | `C599887` *(原单C64705为50V)* | 10 / 2 / **8 (50V)** | **2** | **新买 2 颗 100 V**（或用余料 `100nF/100V C113803`） |
| **升耐压/新增** | `51 Ω 2 W` (`2512 RC2512FK-7W51RL`) | `C326579` *(原单C41977为1W)* | 10 / 4 / **6 (1W)** | **4** | **新买 4 颗 2 W**（台架临时可用余料 `1W`） |
| **新增 LED** | `0603 LED` 蓝2(`C2986058`)/黄绿4(`C2289`)/黄2(`C72038`)/红2(`C2286`) + `1 kΩ`×10(`C21190`) | 见左 | 0 / 0 / **0** | **10+10** | **新买 LED 共 10 颗 + `1 kΩ` 10 颗** |
| **直接复用** | `TLV75533PDBVR` (`C404027`)、晶振 `X1` (`C13738`)、`532610471` (`C696092`) | 见左 | 5 / 2 / **3** | **2** | **直接复用** |
| **直接复用** | `22 µH` 电感 (`C83454`) | `C83454` | 10 / 2 / **8** | **2** | **直接复用**（1.8 A 额定 / 2.2 A 饱和，板载负载 <0.2 A） |
| **直接复用** | `SMBJ33CA` (`C78420`) / `1812L005/90QR` (`C55089864`) | 见左 | `C78420` 按码余 10*(若有替换约余6)* / `C55089864` 余 **6** | **2 / 4** | **确认实物余量 ≥2 / ≥4 后复用** |
| **直接复用** | `PESD2CANFD36LT-QR` (`C7327370`) | `C7327370` | 10 / 5 / **5** | **4** | **直接复用** |
| **直接复用** | `100nF/100V`(`C113803`)、`100nF/50V`(`C14663`,余74需22)、`1uF`(`C5673`)、`10uF/25V`(`C96446`)、`4.7uF`(`C69335`)、`22uF`(`C12891`)、`4.7nF`(`C115052`)、`12pF`(`C5137591`) | 见左 | 余 **8~97 颗** | 各 2~22 颗 | **全部直接复用**；`C_VDDA2` (`10nF`) 用 `C57112` 或复用 `C14663` |
| **直接复用** | `100kΩ`(`C25803`)、`24.9kΩ`(`C25962`)、`10kΩ`(`C2906982`)、`22Ω`(`C23345`)、`60.4Ω`(`C2933738` 备用DNP) | 见左 | 余 **96~100 颗** | 各 0~10 颗 | **全部直接复用**（`C_TS/R_TS` 默认 DNP） |

### 6.5 `firmware/` 双板通用固件升级要点（`v1.1.0` 已同步修复并验证）

1. **修复时间戳竞态下溢 Bug**（[bridge_core.c](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/firmware/src/bridge_core.c)）：`port_housekeeping_1ms()` 使用有符号差值计算 `elapsed_ms_since(now_ms, then_ms)`，防止 `main.c` 读 `g_tick_ms` 后被 `SysTick`/`CAN_RX` 抢占引起无符号减法下溢误中止/丢弃新帧；`pump_tx_locked()` 在入硬件邮箱前同步剔除超龄帧。
2. **修复 `clock_init()` 与 HSE 强制门禁**（[main.c](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/firmware/src/main.c)、[bridge_config.h](file:///d:/Documents/source/RMU2027_8Pin_Protection_Kit_v2/firmware/src/bridge_config.h)）：回退 HSI 前校验 `SWS_HSI` 与 `PLLRDY==0` 超时；仅当 `HSE 72 MHz` 锁死（或编译 `-DBRIDGE_REQUIRE_HSE_LOCK=0` 且成功进入 `HSI 36 MHz PLL` 时）才使能 CAN（绝不对 8 MHz 原始 HSI 套用 36 MHz CAN 波特率），并通过 `PC0/PC1/PC2` 驱动 3 颗诊断灯（仍兼容前两块未接灯的老板卡，前提实板对应焊盘确为悬空）。
3. **固件编译与单元测试结果**：`arm-none-eabi-gcc` 0 警告编译通过，宿主机 **11 项**单元测试（含 `test_10` 抢占时间戳防下溢、`test_11` TX 中断前剔除过期帧）全部通过。
