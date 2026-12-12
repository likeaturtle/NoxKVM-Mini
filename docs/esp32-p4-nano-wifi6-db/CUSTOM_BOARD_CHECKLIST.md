# 微雪衍生 KVM 开发板硬件调整清单

**有线版和 Wi-Fi 版共用一张 PCB，均装配并启用 240×240 ST7789P3 SPI 屏、背光和 SW2/SW3 两枚菜单键。** 两版都支持设备状态、双键菜单和 HDMI 本地预览，被控机的 HDMI 直接接入板载 TC358743XBG。产线只烧 P4。有线版经 IP101 联网，Wi-Fi 版由 P4 给空白 C5 写入配套固件，并支持屏上取码配网。以下引脚是首板提案，投板前需与实际网表逐项核对。

| 对照对象 | 对本板的影响 |
| --- | --- |
| upstream Mini W | 复用 SDIO ROM 首刷、启动校验、SPI 屏和双键菜单。自制板的 GPIO 分配见下表。 |
| 微雪移植基线 `e7bb5df` 至 `80898f4` | 沿用已在微雪板验证的 C5 总线、TF 槽位、桥片控制总线和双通道 CSI。原型实测为 P4 v3.2、16 MB Flash、32 MB PSRAM，两种微雪固件均曾通过外接 V1.0 桥板在浏览器显示 1080p30 输入。 |
| 12 月 11 日合并 `d856aee`，纳入 upstream 至 `b602865` | EDID 标识、HDMI 源检测、Wi-Fi 重连、IP101 组播过滤和 USB HID 的更新均可沿用本表接线。TF 修正 `b29ef72` 适配了无独立检卡线的卡座，驱动已通过四种板型配置的交叉编译。微雪板有线版已实测空闲热插拔及写入中拔卡后的恢复，微雪板 Wi-Fi 版和衍生板两种装配仍待实测。[合并与 TF 验证记录](HANDOFF.md#upstream-tf) |

依据见[微雪主板原理图第 3 页](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/hardware/schematics/ESP32-P4-NANO-WIFI6-DB.pdf)、[V1.0 桥板原理图](tc358743-schematic.png)、[upstream 原板引脚表](https://github.com/jetkvm/mini/blob/3fbf732/docs/hardware-variants.md)和[微雪实板记录](HANDOFF.md)。

## 1. 原理图用引脚表

中列均为 **P4 GPIO**，右列的 C5 编号均为 **C5 自身的 IO**。按有线与 Wi-Fi 共板方案，两版均装完整的 IP101 网口电路；有线版可仅将 C5 模组标为不贴装，其余板上元件使用同一份料单。ES8311 和 DSI 扩展座仍可按产品需求选配。

| 信号 | P4 | 对端及改动 |
| --- | --- | --- |
| C5 SDIO CLK / CMD | 18 / 19 | C5 IO9 / IO10，沿用微雪 slot 1 |
| C5 SDIO D0 / D1 / D2 / D3 | 14 / 15 / 16 / 17 | C5 IO8 / IO7 / IO14 / IO13，沿用 4 位布线 |
| C5 EN / BOOT | 54 / **33** | EN 沿用微雪，新增 GPIO33 → C5 IO28。桥片 INT 单独留测试点 |
| IP101 RMII 与管理总线 | CRS_DV 28，RXD0/1 29/30，TXD0/1 34/35，TX_EN 49，REF_CLK 50，MDC 31，MDIO 52，RST 51 | 沿用微雪 PHY 地址 1、外部 50 MHz 时钟输入 P4、PHY 供电和绑带、网络变压器及 RJ45。保留 GPIO35 的 P4 BOOT 电平。 |
| 桥片 SDA / SCL / RESETN | 7 / 8 / 32 | 接 TC358743 G4 / H4 / G5。GPIO32 开漏，板内直连取代飞线 |
| 桥片 CSI 时钟 / 数据 0、1 | P4 专用 CSI 焊盘 | 桥片 TX → P4 RX，三对差分，见第 4 节 |
| LCD MOSI / SCLK / BL_PWM | 3 / **5** / 4 | SCLK 从原板 GPIO13 移开，给微雪 ES8311 的 MCLK 留位 |
| LCD D/C / RESET / CS | **20 / 21 / 22** | 使用微雪空闲 GPIO，避开原 Mini W 屏控与 C5 D0–D2 的重叠 |
| SW2 / SW3 | **47 / 23** | 两键按下接地。原 Mini W 的 SW3 在 GPIO17，会与 C5 D3 重叠 |
| TF CLK / CMD / D0–D3 / 电源使能 | 43 / 44 / 39–42 / 45 | 沿用微雪 slot 0、4 位和低有效卡电源开关，保留 LDO4 的 3.3 V I/O 供电。两版均可采用无独立检卡线的接法，GPIO45 专用于卡电源使能。 |
| P4 下载与日志 | TX 37 / RX 38 | 保留 USB 转 UART、P4 BOOT 和 RESET。与被控电脑通信走 P4 专用 USB HS D+/D− |

保留微雪 P4 GPIO6 → C5 IO2 的位置时，按 C5 模组的晶振配置核对 IO2/MTMS 在下载模式所需电平。旧图这根线是经 0 Ω 的独立连接；新板的 BOOT 控制走 GPIO33。GPIO7/8 共享 I²C 时，所有器件合计只设计一套满足负载的有效上拉。[微雪 GPIO 表](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/docs/zh_CN/hw-reference/user-guide.md) · [当前板级定义](../../components/jetkvm_board_config/include/jetkvm_board_config.h)

## 2. C5 可由 P4 从空片首刷

| C5 模组引脚 | 首板连接 | 复位时的作用 |
| --- | --- | --- |
| IO26（模组 34 脚） | 增加外部下拉，原微雪图悬空 | SDIO ROM 下载时采样为 0 |
| IO27（35 脚） | 将微雪 R17 上拉改为下拉，阻值按内部上拉、漏电和低电平门限核算 | SDIO ROM 下载时采样为 0 |
| IO28 / BOOT（4 脚） | 接 P4 GPIO33，外部上拉至 3.3 V，可用 10 kΩ 起配 | P4 复位或高阻时默认正常启动。下载时由 P4 拉低 |
| EN / CHIP_PU（45 脚） | 接 P4 GPIO54，保留微雪的 EN 上拉和 RC 位置 | P4 拉低复位，释放后 C5 采样绑带。同步观测 EN 与 BOOT |

- [ ] 选用支持 SDIO 从机和 ROM SDIO 下载的 C5 模组修订。按模组资料核对封装编号、Flash 容量、晶振以及天线接口。微雪参考件为 ESP32-C5-MINI-1U，配外接天线。
- [ ] 按 `IO26/27/28 = 0/0/0` 进入 Joint Download Boot 1。EN 上升后保持绑带有效至少 3 ms。完成写入后先使 IO28 为高再复位，从 Flash 启动。校核 IO25、MTDI 的 SDIO 采样边沿绑带，给定确定电平并与 P4 下载时序匹配，尤其要验证 ROM 阶段。
- [ ] 复用 slot 1 的 CLK、CMD 和四根数据线。按模组参考电路核对 SDIO 上拉、驱动强度和串阻位置；在 ROM 识别和运行期 40 MHz 两种条件下分别测信号。TF 使用 slot 0。
- [ ] 留 C5 UART0 TX/RX、EN、BOOT、3V3 和 GND 测试点，探针可达。设计调试夹具时避免与 P4 的推挽输出同时驱动。采购时确认 ROM 下载可用，核对交付模组的 eFuse 状态。

前述连接允许 P4 在 C5 Flash 空白时通过 ROM 写入；以后 P4 携带新版从机镜像，同一路径也可处理版本更新和写入中断后的恢复。[乐鑫 C5 绑带、复位时序和 SDIO 接线](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c5/schematic-checklist.html#strapping-pins) · [C5 数据手册第 3 章](https://documentation.espressif.com/esp32-c5_datasheet_en.pdf#page=35) · [项目首刷实现](../../components/jetkvm_c5_wifi/jetkvm_c5_wifi.c)

## 3. 本地屏和两枚菜单键

- [ ] **屏接口**选定具体的 240×240 ST7789P3 面板或模组，确认支持四线 SPI、独立 D/C、SPI mode 0、20 MHz、RGB565。连接 SCLK、MOSI、CS、D/C、RESET、背光、电源与地，现有驱动无需 MISO。按采购料号的 FPC 图逐脚核对触点朝向、电压、背光极性和屏内已有元件后再定封装。微雪的 DSI 座可作为扩展，首板本地 UI 走 SPI。[屏组件硬件说明](../../components/jetkvm_screen/README.md)
- [ ] **背光**按面板额定电流选择限流/恒流驱动和开关管，GPIO4 只送 PWM。匹配固件的 20 kHz 调光及占空比增加时变亮的方向，复位期默认灭。按满亮、Wi-Fi 发射、TF 写入和视频采集同时工作的情况核算 3.3 V/输入电源峰值。
- [ ] **按键**SW2、SW3 各用独立 10 kΩ 上拉至对应 3.3 V I/O 域，常开触点按下接地。GPIO47 所在的 VDD_IO_5 要在屏幕按键初始化前稳定；若由可控 LDO4 供电，在启动顺序中落实。机壳标注和安装方向按屏幕旋转后的实际菜单验证。P4 BOOT、P4 RESET 另设维护入口。[按键实现](../../components/jetkvm_screen/jetkvm_screen_buttons.c)

## 4. TC358743XBG 直接上主板

按 V1.0 桥板的**有效信号路径**绘制 HDMI 输入页，省去原来串在路径上的 J3、15 芯排线和桥板 FPC。以下球位对应 XBG 封装，建库后要对照东芝球阵图检查 A1 和底视图方向。[V1.0 桥板](tc358743-schematic.png) · [东芝 TC358743XBG 数据手册，信号表及球阵图](https://toshiba-semicon-storage.com/info/TC358743XBG_datasheet_en_20260305.pdf?did=35655&prodName=TC358743XBG)

| 原理图项目 | 连接及审图要点 |
| --- | --- |
| HDMI 输入 | Type-A 母座的 TMDS D0、D1、D2、CLK 四对分别到桥片同名 HDMI RX 对。入口保留低电容 ESD，按 V1.0 图核对连接器屏蔽和返回路径。接口 18 脚的源端 +5 V 接检测路径至 HPDI（H2），19 脚由 HPDO（H1）向源端报告热插拔。+5 V 检测网与板卡电源分网。 |
| EDID / DDC | HDMI 15/16 脚 SCL/SDA 经过适配 5 V HDMI 侧与桥片侧的 DDC 电路，到 H3/G3。P4 通过另一条控制 I²C 写入桥片内部 EDID。分别命名 DDC 与 P4 I²C 网络，核对 HDMI 源先上电时的反灌路径。 |
| P4 控制与复位 | GPIO7/8 到 G4/H4，驱动用 7 位地址 0x0F、100 kHz。VDDIO2 选 3.3 V 时将该段控制总线上拉到兼容的 3.3 V；去掉旧桥图的 R7/R12 分压及 R8/R13 到“1V8”的上拉支路。GPIO32 开漏到 G5 RESETN，沿用 10 kΩ 到 VDDIO2 的上拉。INT（B3）留测试点，固件沿用轮询。 |
| 参考时钟 | 3.3 V 有源 27 MHz 振荡器接 H5 REFCLK，靠近桥片放去耦，输出端预留串阻，V1.0 用 22 Ω。电源、时钟稳定后再释放复位。 |
| CSI-2 输出 | E8/E7（D0+/−）、D8/D7（D1+/−）、C8/C7（CLK+/−）分别到 P4 专用 CSI D0、D1、CLK 同名同极焊盘。首板按现有驱动走两条数据通道，D2/D3 不布到 P4。 |
| 桥片电源 | 按球位逐个核查 VDDC1/C2、VDD_MIPI、AVDD12 为 1.2 V，AVDD25 为 2.5 V，AVDD33、VDDIO1 和本方案的 VDDIO2 为 3.3 V。按各电源组就近去耦，参考 V1.0 的模拟支路磁珠并核算稳压器负载、热耗和上电波形。P4 自身的 LDO3 → VDD_MIPI_DPHY 为 2.5 V，桥片的 VDD_MIPI 为独立的 1.2 V 网。 |
| 固定脚和可选接口 | REXT 经 2 kΩ ±1% 到 AVDD33，TEST、VPGM 按手册接地。未使用音频 PLL 功能时，按东芝要求分别处理 BIASDA、PFIL、PCKIN 的 0.1 µF 至模拟地，DAOUT 悬空。当前 KVM 声音走 USB Audio，桥片 I²S 排针可省。 |

- [ ] **布局**先确定 HDMI 座、ESD、桥片、P4 的位置，再定叠层。HDMI TMDS 与 MIPI D-PHY 按各自规范和板厂叠层设置差分阻抗、对内偏斜及过孔约束；保持连续参考地，避免测试支线和高速对跨分割。按实际 BGA 封装和板厂能力复核逃线、过孔、阻焊及贴装方向。
- [ ] **调试点**保留 3.3 V、2.5 V、1.2 V、SDA/SCL、RESETN、HPDI/HPDO 以及邻近地。示波器在振荡器输出端就近探测。USB 目标口走 P4 专用 HS D+/D−；若独立供电，按设备角色处理 CC、主机 VBUS 检测及防反灌，同时保留独立 UART 调试口。[目标 USB 接线说明](README.md#p2-usb-c)

## 5. 与原理图一起交付的固件改动

| 项目 | 实现及检查 |
| --- | --- |
| 板型与镜像 | 为自制板增加有线和 Wi-Fi 两个构建目标及各自的 OTA SKU，共用屏、双键和 HDMI 的板级能力定义。Wi-Fi 目标额外启用 C5 ROM 刷写。将两种镜像加入识别和发布工具。 |
| 共板的两种装配 | 两种自制板镜像共用屏、按键、TC358743、TF 和 USB 的引脚定义，各用独立 OTA SKU。Wi-Fi 镜像启用 C5 首刷、Wi-Fi 和 BLE；有线镜像跳过 C5 首刷和 BLE，关闭 ESP-Hosted，slot 1 空闲，经 IP101 联网。微雪板有线版 `waveshare_ethernet` 的网络、本地屏和按键启动路径可供参考。 |
| 存储与内存 | 自制板显式继承微雪 TF 的 slot 0、GPIO45 低有效供电、无检测开关时的 CMD13 轮询；同步检查构建条件和驱动条件。按原型从 QIO Flash、200 MHz PSRAM 起步，启屏后实测视频预留缓冲及剩余连续内存。[TF 构建配置](../../components/jetkvm_virtual_media/CMakeLists.txt) · [微雪无线配置](../../sdkconfig.waveshare_wifi.defaults) |
| C5 | 扩展 [C5 组件构建条件](../../components/jetkvm_c5_wifi/CMakeLists.txt)，嵌入 bootloader、分区表、初始 OTA 数据和从机应用，启用 `CONFIG_SERIAL_FLASHER_PORT_SDIO`。刷写器及 ESP-Hosted 运行驱动都使用第 1 节引脚。启动时校验不可变段，仅改写差异段；版本一致时保留 bootloader 管理的 OTA 数据。刷后释放 SDIO，再启动 Hosted，并核对 P4 应用能放进 6 MiB OTA 槽。 |
| 镜像配对 | 首次移植优先验证仓库内置的 2.12.3 从机镜像与原版 `RX_MAX_SIZE` 接收配置，先确认模组 Flash、晶振、Wi-Fi 和 BLE 均兼容。微雪台架验证的是出厂 2.12.9 配 `streaming`；选用该组合时需有可再分发、可复现的匹配镜像。将镜像和对应 P4 参数作为同一发布物管理。[从机镜像说明](../../components/jetkvm_c5_wifi/firmware/README.md) |
| 屏幕、按键及采集 | 两个构建目标均设置 `JETKVM_BOARD_HAS_LOCAL_SCREEN=1` 和 `CONFIG_JETKVM_SCREEN_BUTTONS=y`，共用第 1 节的 SPI、背光和按键引脚，启动屏幕、双键菜单及本地预览。有线版显示以太网状态和 IP 地址，Wi-Fi 版另提供随机配网码与热点二维码。两版桥片均使用 GPIO7/8、GPIO32 开漏复位和轮询。[板级头文件](../../components/jetkvm_board_config/include/jetkvm_board_config.h) · [启动流程](../../main/main.c) |

## 6. 首板验收记录

| 顺序 | 操作 | 通过条件 |
| --- | --- | --- |
| 1 | 限流上电，先检查各电源轨、P4 UART、C5 EN/BOOT、桥片 REFCLK/RESETN | 记录轨压、纹波、复位波形和 P4 Flash/PSRAM 容量。P4 可独立重复下载。 |
| 2 | 用空白 C5 只烧 P4，冷启动两次 | 第一次日志依次出现 ROM 识别 C5、写入、校验、正常启动及 Hosted 版本。第二次校验命中并跳过写入。记录 C5 绑带采样和 SDIO 时钟波形。 |
| 3 | 在专用测试板上更新配套 C5 镜像，并在一次写入中断电再上电 | P4 能重新进入 ROM，补写并校验，随后 Wi-Fi/BLE 可用。TF slot 0 可挂载，C5 slot 1 可正常通信。 |
| 4 | 用双键第一次配网，重启，再从菜单进入热点 | 屏上显示正式随机码，BLE 配网成功并能重连；短按、长按和背光均正确。热点二维码可用，浏览器能打开设备页面。 |
| 5 | 接 HDMI 源，依次测桥片控制、HDMI 锁定、CSI 和显示 | 读到 0x0F 芯片 ID，256 字节 EDID 回读通过，源端识别显示器；720p30、1080p30 分别记录输入锁定、编码计数、色序和浏览器画面。验证本地预览、回到联网画面、HDMI 拔插重锁。 |
| 6 | 接被控机 USB，同时操作键鼠、传输 TF 镜像并运行视频 | BIOS/UEFI 能用键盘，目标机可从虚拟介质启动。记录同时负载下的供电、温升、掉线、丢帧和复位；按[仓库验收规则](../../AGENTS.md)运行对应 integration、e2e 和综合负载，并验证自制板 SKU 的 OTA。 |
| 7 | 有线版留空 C5，烧自制板有线镜像。冷启动后用双键操作菜单，接 HDMI 源，拔插网线 | 看到开机画面，双键短按和长按可完成导航与选择。屏上可查看本地 HDMI 预览；网线重连后，屏上 IP 与 DHCP 地址一致，浏览器可达并出画。复验 TF 挂载及 USB 键鼠。 |
| 8 | 两版分别带卡冷启动、空槽启动后插卡，再用可丢弃数据的测试卡验证传输中拔卡和重新插卡 | 带卡能挂载，空槽能启动并在插卡后识别；拔卡后传输结束并报告移除，重新插卡后容量和文件列表恢复。Wi-Fi 版同时确认 C5 的 slot 1 仍能通信。 |

**投板前待定**：具体面板及 FPC 料号、背光电流、C5 模组订货号与绑带阻值、电源预算、PCB 叠层及高速规则。现有微雪记录覆盖外接桥的部分链路；空片首刷、板载桥、本地屏与双键组合均须由新板实测。
