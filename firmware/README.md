# RMU 2027 8 芯隔离保护套件双 CAN 网关固件 (`STM32F105RBT6`)

## 1. 统一双板固件架构

本固件采用**零外部依赖的裸机 C（Bare-Metal C + CMSIS）**编写，**同一份编译产物 (`rmu2027_can_bridge.elf/.bin/.hex`) 可直接烧录到 Host Board (`U9`)、Module Board (`U6`) 与 Motor CAN 通用转发小板 (`U3`, Sheet 4) 上**，无需条件编译区分：

| 引脚 / 外设 | 芯片功能 | Host (`U9`) / Module (`U6`) 对应侧 | 电机 CAN 转发板 (`U3`, Sheet 4) 对应侧 |
| :--- | :--- | :--- | :--- |
| `PD0` / `PD1` | `16.000 MHz` HSE 晶振 | 主逻辑/模块晶振（72 MHz SYSCLK，36 MHz PCLK1） | 16 MHz 晶振（72 MHz SYSCLK，36 MHz PCLK1） |
| `PB8` / `PB9` | `CAN1_RX` / `CAN1_TX` (Remap1) | 受保护内侧（裁判主干 / 测速模块） | 安全内侧 `J_SAFE`（MC02 / 电机电调） |
| `PB12` / `PB13` | `CAN2_RX` / `CAN2_TX` (Default) | 暴露 8 芯侧 `REF_CAN_H/L` | 暴露 8 芯侧 `J_EXT`（`MOT_CAN_H/L`） |
| `PC0` / `PC1` / `PC2` | 推挽输出 (2 MHz) | 悬空未接（若实板焊盘悬空则安全无副作用；复用前须确认未被他用） | `LED_SYS(黄)` / `LED_CAN1(黄绿)` / `LED_CAN2(红)` 诊断灯 |
| `PA13` / `PA14` | `SWDIO` / `SWCLK` | 4Pin SWD 接口 | `J_SWD` (`53261-0471` 4Pin SWD) |
| `BOOT0` | `10 kΩ` 下拉接地 | 上电固定从 Flash 启动 | 上电固定从 Flash 启动 |

### 状态诊断 LED 语义（仅电机 CAN 转发板 `PC0/PC1/PC2` 贴装）

| 指示灯 | 引脚 | 熄灭 | 闪烁 | 常亮 |
| :--- | :--- | :--- | :--- | :--- |
| `LED_SYS`（黄） | `PC0 (Pin 8)` | MCU 掉电/复位 | **1 Hz 慢闪**：16 MHz HSE 正常；**10 Hz 快闪**：HSE 失败（已锁定禁发 CAN） | 程序跑飞或死机 |
| `LED_CAN1`（黄绿） | `PC1 (Pin 9)` | `J_SAFE` 空闲已同步 | 有报文收发活动（按主循环 1 ms 拍计数保持 ~120 ms，10 Hz 闪烁） | `Bus-Off` / `INAK` / `Error-Passive` 或 **HSE 失败被禁能 CAN** 告警 |
| `LED_CAN2`（红） | `PC2 (Pin 10)` | `J_EXT` 空闲已同步 | 有报文收发活动（按主循环 1 ms 拍计数保持 ~120 ms，10 Hz 闪烁） | `Bus-Off` / `INAK` / `Error-Passive` 或 **HSE 失败被禁能 CAN** 告警 |

## 2. 为什么选择裸机而非 Zephyr

1. **硬件发送队列保序 (`MCR.TXFP = 1`)**：Zephyr `can_stm32_bxcan.c` 默认清除 `TXFP`（按 CAN ID 仲裁发送而非入队时间顺序），而本转发器开启 `TXFP = 1`，保证同向突发报文严格按接收顺序发出。
2. **中断直通低延迟 (< 2 µs)**：在 `CANx_RX0_IRQHandler` 内直接读取硬件 FIFO0 并写入对侧空闲邮箱（或 64 帧 SRAM 软件环形队列），避免 RTOS 线程切换与 `k_mutex` 阻塞。
3. **8 芯短接与无 ACK 故障隔离**：
   - `CAN1` 中断优先级 (`1`) 严格高于 `CAN2` (`2`)，暴露侧故障绝不抢占内侧服务；
   - 关闭 `ERRIE`/`LECIE` 防止总线短路引起错误中断风暴，改由 1 kHz `SysTick` 巡检 `ESR`/`MSR`；
   - **Bus-Off (`ESR.BOFF`) / 未同步 (`MSR.INAK`)**：立即 `ABRQ` 中止故障侧全部邮箱并清空其过期软件队列，对侧完全无感；硬件 `ABOM = 1` 在故障撤除后自动完成 `129×11` 隐性位恢复；
   - **无 ACK / Error-Passive 阻塞**：单个硬件邮箱停留超过 `8 ms` 自动 `ABRQ` 取消，队列中超过 `15 ms` 的陈旧报文自动丢弃；
   - **带短路冷启动不卡死**：上电时若 `CAN2` 已被显性拉死，`bxCAN` 初始化采用有限超时等待 `INAK` 退出，不会死等阻塞 `CAN1` 初始化。
4. **独立看门狗 (`IWDG`)**：开启约 `400 ms` 硬件看门狗，并在 `DBGMCU->CR` 使能调试暂停看门狗，兼顾实车抗跑飞与 SWD 调试。

## 3. CAN 位时序参数 (`1 Mbps` 默认)

- 时钟树：`16 MHz HSE -> PREDIV1 (/2) = 8 MHz -> PLL (*9) = 72 MHz SYSCLK -> APB1 (/2) = 36 MHz PCLK1`
- 默认开启 `BRIDGE_REQUIRE_HSE_LOCK=1`：若 16 MHz 外部晶振未起振或 PLL 未锁，安全回退到 HSI 后**自动禁止使能 CAN**（防止 ±2% 温漂在 1 Mbps 总线上制造错误帧）并让 `LED_SYS` 10 Hz 快闪告警；仅无晶振台架裸芯片调试时可编译 `-DBRIDGE_REQUIRE_HSE_LOCK=0`。
- `bxCAN` 位时序：`Prescaler = 2` (`18 tq/bit`), `SYNC = 1 tq`, `TS1 = 14 tq`, `TS2 = 3 tq`, `SJW = 2 tq`，采样点 **`83.33%`**。可通过 `make CAN_BITRATE_BPS=500000UL` 或 `250000UL` 切换速率。

## 4. 编译、单元测试与烧录（Debian WSL）

```bash
cd /mnt/d/Documents/source/RMU2027_8Pin_Protection_Kit_v2/firmware

# 1. 编译双板统一固件 (.elf / .bin / .hex)
make clean && make

# 2. 运行宿主机单元测试 (11 项状态机与故障隔离测试)
make test

# 3. 通过 OpenOCD 烧录 (ST-Link 或 CMSIS-DAP)
make flash-stlink
# 或
make flash-dap

# 4. 通过 SWD 读取实时诊断结构体 g_bridge_diag
make diag-stlink
```

### Windows 下使用 STM32CubeProgrammer 烧录

若探针接在 Windows 主机侧（未透传到 WSL），可直接使用 Windows 版 **STM32CubeProgrammer** 打开编译生成的：
- `firmware/build/rmu2027_can_bridge.hex`（或 `.bin` 烧录到 `0x08000000`），分别通过两块板卡的 4Pin SWD 接口（`CN3` / `CN1`：`3V3`, `SWDIO`, `SWCLK`, `GND`）下载即可。
