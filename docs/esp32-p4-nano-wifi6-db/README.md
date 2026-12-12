# 微雪 ESP32-P4-NANO-WIFI6-DB 移植方案

已编译好固件时，可直接按[微雪板中文烧录指南](../../README.md#waveshare-flash)选择镜像、连接 Type-C 串口并验证启动。

本指南适用于微雪 ESP32-P4-NANO-WIFI6-DB 开发板，使用外接 TC358743XBG 桥板、15 针 CSI 排线和单独的复位线。自制衍生板计划集成桥片，有线和 Wi-Fi 两种装配都启用 SPI 屏和双键菜单。画原理图时请使用[自制板硬件调整清单](CUSTOM_BOARD_CHECKLIST.md)。

微雪板有线版和微雪板 Wi-Fi 版共用[外接 SPI 屏与双键接线](#wired-spi-screen)。有线版 `waveshare_ethernet` 使用固件 SKU `waveshare-p4-nano-wifi6-db-ethernet`，旧构建参数 `waveshare_nano_wifi6_db` 也指向它。无线版 `waveshare_wifi` 使用独立 SKU `waveshare-p4-nano-wifi6-db-wireless`。两版均已在用户的 TC358743 V1.0 桥板上锁定 1080p30 输入，并验证浏览器出画。USB 键鼠和音频的被控机端行为、桥板 I²C 空闲电压及长时间视频性能仍待实测。

无线版通过 SDMMC slot 1 使用板载 C5。实测的出厂从机固件为 2.12.9，配合 P4 的 streaming 接收模式已通过 BLE 配网和重启重连。微雪原板的 C5 BOOT 只引到排针，IO27 经 R17 上拉，P4 控制 EN；这套接线下，空白 C5 需要独立首刷。已经能通信的 C5 可在具备从机 OTA 支持及分区时经 SDIO 更新，当前微雪固件尚未集成该升级流程。[C5 镜像与刷写机制](../../components/jetkvm_c5_wifi/firmware/README.md)

按[项目构建说明](../../README.md#build-and-flash)准备 ESP-IDF 6.0.2 并构建 Web UI，然后在项目根目录执行：

```sh
idf.py -B build-waveshare-ethernet -DJETKVM_BOARD_VARIANT=waveshare_ethernet build
idf.py -B build-waveshare-wifi -DJETKVM_BOARD_VARIANT=waveshare_wifi build
```

检查应用镜像身份可执行 `python3 tools/mini_image.py <构建目录>/jetkvm-mini.bin`，输出版本号和 SKU。有线配置使用 QIO Flash、200 MHz PSRAM 和 WARN 级引导日志。12 月 10 日实测的有线 HDMI 应用镜像为 4,315,632 字节，在 6 MiB OTA 槽内余 31%。有线版首次整片烧录使用 `build-waveshare-ethernet/jetkvm-mini-full.bin`，起始地址为 `0x0`。镜像校验与主机启动路径测试已通过。

**合入上游前的实板验证。** 固件 `0.5.0-p4.1` 已在 ESP32-P4 v3.2、16 MB Flash、32 MB PSRAM 的微雪板上启动。串口报告有线无屏模式，启动约 4.7 秒后通过 DHCP 取得 IPv4 地址，浏览器成功加载 JetKVM 首次设置页面（`/welcome`）。首个有线无屏版本曾在 TF 服务未初始化时报告虚拟介质状态读取失败。本次启用 TF 后，实板以 4 位、40 MHz 挂载了容量 31,914,983,424 字节的卡，镜像目录为 `/sdcard/jetkvm/images`。局域网请求 `GET /storage/space` 返回 31,757,516,800 字节可用空间，`GET /storage/files` 返回 HTTP 200。USB 主机从镜像启动、首次设置持久化和网线重连仍待验证。

**合并后的 TF 复验。** 12 月 11 日的修正 `b29ef72` 使微雪版在独立检测任务里使用 CMD13，并保留单块和多块写入的每事件 3 秒超时上限。GPIO45 仍用于卡供电。微雪板有线版已实测空闲拔卡和上传中拔卡。两次插回原卡后均自动挂载并可再次上传。上传中拔卡会返回写入错误，本次留下的零字节 `.incomplete` 文件可在重插后删除。两版仍待验证带卡冷启动和空槽启动后插卡，微雪板 Wi-Fi 版另待复测上述热插拔流程。[合并及验证记录](HANDOFF.md#upstream-tf)

仅验证无外设启动时，保留网线和 Type-C 串口，拔下屏幕、TF 卡、采集桥与目标 USB。用 `idf.py -B build-waveshare-ethernet -p <串口> flash monitor` 写入后，核对串口板型日志和 `ETH Got IP` 地址。在同一局域网从浏览器打开该 IP，完成网页首次设置并重启，确认设置保留；拔插网线后再验证网页可达。

<a id="wired-spi-screen"></a>

## 微雪板有线版与 Wi-Fi 版的屏幕和按键接线

两个版本均使用 SPI2、20 MHz 驱动 240×240 ST7789P3，支持两枚外接常开按键。断电接线，并按模组资料确认 VCC 支持 3.3 V、BL 接受高电平有效的 3.3 V PWM 控制信号。若 BL 是 LED 供电脚，需按模组规格配置背光驱动。[微雪排针图](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/assert/Header.webp)

| 屏幕丝印 | BL | CS | DC | RST | SDA（MOSI） | SCL（SCLK） | VCC | GND |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 微雪排针 | P1-12 | P1-16 | P1-13 | P1-15 | P2-9 | P1-11 | P1-1 | P1-14 |
| 板端信号 | GPIO4 | GPIO22 | GPIO20 | GPIO21 | GPIO3 | GPIO5 | 3V3 | GND |

两枚常开按键使用 ESP32-P4 内部上拉，每个按键只接信号和地。松开为高电平，按下为低电平。

| 按键 | 信号脚 | 常开触点另一端 |
| --- | --- | --- |
| SW2 | P2-15（GPIO47） | P1-9（GND） |
| SW3 | P1-7（GPIO23） | P1-9（GND） |

固件在屏幕启动前启用 LDO4，空 TF 卡槽也能使用按键。按默认屏幕方向，在亮屏的状态页短按任一键进入菜单，短按 SW2 下移，长按 SW2 约 0.7 秒选中普通菜单项，短按 SW3 返回。转屏后按屏边图标操作。串口应出现 `SW3=GPIO23 top, SW2=GPIO47 bottom drive the local UI`。

实板验收时，冷启动观察开机图标。串口应出现 `ST7789P3 ready` 和 `MOSI=3 SCLK=5 DC=20 RST=21 CS=22 BL=4`。SPI 接口只有发送线，实际出画和背光需目视确认。微雪板有线版接入网线取得 DHCP 地址后核对屏上的 IP。接入有效 HDMI 源后拔下网线，确认本地预览出画；重新接入网线，确认屏幕恢复状态页、浏览器恢复视频。

微雪板 Wi-Fi 版使用 GPIO14–19 与 GPIO54 连接板载 C5。首次配网时用浏览器通过 BLE 连接设备，读取屏上的六位码。入网后核对首页的 SSID 和 IP，再用按键进入 `Hotspot Mode`，验证热点信息与入网二维码。[蓝牙配网步骤](../../README.md#waveshare-wifi-setup)

## 硬件连接

被控电脑的 HDMI 输出接桥接板的 HDMI 输入。桥板选用标有 **15PIN** 的 CSI 接口，与微雪 **J3（CAM）** 按下表同号相连。首次断电装配时，用万用表确认两端 1 脚相通、15 脚相通，并核对 15 脚对地无短路。排线露铜面的朝向由实际连接器决定。[桥接板原理图（用户提供，V1.0）](tc358743-schematic.png) · [微雪原理图（第 3 页）](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/hardware/schematics/ESP32-P4-NANO-WIFI6-DB.pdf)

| J3 和桥板 15PIN 的针号 | 信号 | 用途 |
| --- | --- | --- |
| 1、4、7、10 | GND | 公共地 |
| 2、3 | CSI D0−、D0+ | 第一条数据通道 |
| 5、6 | CSI D1−、D1+ | 第二条数据通道 |
| 8、9 | CSI CLK−、CLK+ | 差分时钟 |
| 11 | CSI_IO0 ↔ CAM_GPIO | 微雪端经电阻上拉，桥板端经 R4 接低有效 RESETN |
| 12 | 桥板 NC | 留空 |
| 13、14 | SCL、SDA | 分别接 P4 GPIO8、GPIO7，与板载外设共享 I²C |
| 15 | 3.3 V | 为桥板和板载 27 MHz 振荡器 X1 供电 |

- **硬件复位。** 从微雪排针 GPIO32 单独引线到桥板 `CAM_GPIO`；按图，桥板 22PIN 的 6 脚也连接此网，可在断电时确认实际焊点。GPIO32 以开漏方式拉低复位、释放后由上拉电阻拉高。只接 15 针排线时，P4 无法主动拉低复位脚。桥板 H2 的 1 脚为 INT，微雪版使用轮询，H2 的 INT 可留空。
- **控制总线。** 微雪端 SCL/SDA 各经 2.2 kΩ 上拉到 3.3 V，桥板 R8/R13 各经 4.7 kΩ 接标为 `1V8` 的分压节点。首次上电先测两线空闲电压，并与 P4 和桥芯片两端的输入门限核对。图中桥片 VDDIO2 为 3.3 V，按其规格，高电平至少为 2.31 V。随后以 100 kHz、7 位地址 `0x0F` 连续读取芯片 ID，分别记录冷启动和硬复位后的结果。[东芝数据手册，第 10、18 页](https://toshiba-semicon-storage.com/info/TC358743XBG_datasheet_en_20260511.pdf?did=35655&prodName=TC358743XBG)
2026-12-10 有线版实测中，驱动在 GPIO7/8 读到桥片 ID，写入并回读了 256 字节 EDID。设备报告 TMDS、PLL 和同步均已锁定，检测到 1920×1080、30 Hz 输入，H.264 编码累计 1064 个 P 帧和 76 个 IDR 帧。用户确认浏览器出画。该次开机初期曾短暂显示 `tmds=0 sync=0`，约在启动第 23 秒完成 CSI 锁定。GPIO32 飞线的实际连接未确认。

## HDMI 无画面时的串口检查

在浏览器中打开远程画面，将被控电脑的 HDMI 输出设为 1280×720、30 Hz，观察启动日志。

| 串口现象 | 如何定位 |
| --- | --- |
| 没有微雪板型日志或没有 `init:probe` | 核对板型和镜像，使用本次源码重新构建 `waveshare_ethernet`。旧版微雪固件会跳过采集。 |
| `bridge bus: sda=7`、`scl=8` 后出现 `bridge address 0x0f did not acknowledge` | 先按上表核对 J3 排线、桥板供电、复位释放、27 MHz 时钟与 SDA/SCL 空闲电压。 |
| 出现 `chip id=`、`program 256-byte EDID`，随后持续 `waiting for HDMI signal` | 控制总线已经可以读桥片。检查 EDID 写入是否报错，再检查 HDMI 信号源是否识别到显示器、HPD 和输出模式。 |
| 出现 `csi:timings de=1280x720`，浏览器仍无图 | 桥片已读到输入时序。继续检查两条 CSI 数据线和时钟线，并记录 CSI 出帧、H.264 编码和浏览器接收统计。 |

<a id="p2-usb-c"></a>

## 目标 USB 与 P2 外接 Type-C 母座

板载 Type-C 接 USB 转串口芯片，用于供电、下载和 UART 日志。ESP32-P4 的高速 USB 数据线同时引到 J2 Type-A 和排针 P2。HID、虚拟介质、USB Audio 和 UVC 摄像头共用这一个设备端口。J2 的 VBUS 接板上 5 V 输出，用 J2 接被控电脑时需隔离两侧的 5 V 电源。[微雪原理图，第 3 页](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/hardware/schematics/ESP32-P4-NANO-WIFI6-DB.pdf) · [排针图](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/assert/Header.webp)

下表用于**板载 Type-C 独立供电，P2 外接 USB 2.0 Type-C 母座连接被控电脑**的台架方案。针号已按原理图核对，转接板枚举与高速传输尚待实测。使用 P2 时 J2 留空。

| 新母座信号 | 接线 |
| --- | --- |
| D+（A6、B6） | 两脚在母座旁相连，接 P2-21（USBD_P） |
| D−（A7、B7） | 两脚在母座旁相连，接 P2-23（USBD_N） |
| GND（A1、A12、B1、B12） | 共接 P2-25（GND） |
| CC1（A5）、CC2（B5） | 每脚各用一颗独立的 5.1 kΩ 电阻接地。两脚保持独立，成品转接板若已装下拉，沿用原电阻 |
| VBUS（A4、A9、B4、B9） | 四脚在母座侧共为主机 VBUS，台架试接时此节点留空，与微雪板 5 V、3.3 V 和 GND 均隔开 |

普通 USB 数据线可保留 VBUS 芯线，隔离点在转接板。断电时确认母座 VBUS 与板上 5 V、GND 均无短接，再接电脑。D+/D− 使用短双绞线。长期自供电设计应通过 5 V 兼容的检测电路感知主机 VBUS，并由固件据此控制设备连接。当前驱动配置为 `self_powered=false`、`vbus_monitor_io=-1`。[USB 驱动](../../components/jetkvm_usb_hid/jetkvm_usb_hid.c) · [Type-C 设备端接法](https://www.synopsys.com/articles/implementing-usb-type-c.html)

<a id="usb-media"></a>

## 网页音频与摄像头排查

先查设备的 `GET /webrtc/stats`。被控电脑完成 USB 枚举并选择设备配置后，`usbHid.mounted` 应为 `true`。若为 `false`，先查 J2 或 P2 到被控电脑的数据连接，以及主机的 USB 设备列表。网页能显示 HDMI 画面只验证了视频采集和网络链路。

| 功能 | 传输方向与验证方法 |
| --- | --- |
| 扬声器 | 被控电脑 → USB Audio → 网页。开启网页扬声器，在被控电脑选择 JetKVM USB 音频输出并播放声音，检查 `audio.enabled`、`audio.streaming` 和递增的 `audio.receivedPackets`。当前固件从 USB 获取主机声音。 |
| 麦克风 | 网页共享的麦克风 → 被控电脑的 USB 音频输入。在被控电脑的录音应用里选中该设备并开始录音。 |
| 摄像头 | 网页共享的摄像头 → 被控电脑的 USB 摄像头（UVC）。在被控电脑选中该设备并开启预览。 |

“目标计算机未使用”表示网页已共享、本次尚未检测到被控端使用该流。仅授予浏览器麦克风或摄像头权限并不能验证整条链路。[网页状态判断](../../frontend/jetkvm-ui/src/components/popovers/HostMediaPopover.tsx) · [本次实板记录](HANDOFF.md)

## 固件改动

| 模块 | 微雪板型的实现要点 |
| --- | --- |
| 板型与启动 | 有线和无线分别采用 `waveshare_ethernet`、`waveshare_wifi`、配置文件、构建目录和固件 SKU。沿用项目 ESP-IDF 6.0.2、依赖锁和补丁。把网络选择与 TF 槽位、显示、按键、桥复位等板级能力分别配置。原有线和无线板型各自构建回归。首版用 UART 报告 IP 和恢复出厂状态，缺屏、缺桥或缺卡时仍可访问网页。检查启动早期的视频缓冲预留是否会先于网络导致启动失败。[构建入口](../../CMakeLists.txt) · [板级定义](../../components/jetkvm_board_config/include/jetkvm_board_config.h) · [启动流程](../../main/main.c) |
| 内存与分区 | 官方 Wiki 标注 32 MB PSRAM，附件硬件参考写 16 MB；微雪网络例程使用 200 MHz，项目默认 250 MHz。先用板卡自检读出 P4 修订、Flash 和 PSRAM 容量，按实板验证的频率启动。检查现有 16 MB Flash 分区和每个 6 MiB OTA 槽的镜像余量，再按视频启动前后最大连续 PSRAM 块评估缓冲预算。[项目配置](../../sdkconfig.defaults) · [分区表](../../partitions.csv) |
| 有线网络 | 复用 IP101 驱动。微雪 PHY 地址为 1，RESET 为 GPIO51，MDC/MDIO 为 GPIO31/52，GPIO50 接外部 50 MHz RMII 参考时钟。按微雪例程核对 RMII 引脚，实测 DHCP、网页首次设置和拔线重连。[网络初始化](../../components/jetkvm_board_network/jetkvm_board_network.c) |
| TF 与虚拟介质 | 使用 SDMMC slot 0、4 位总线，CLK/CMD 为 GPIO43/44，D0–D3 为 GPIO39–42，GPIO45 低有效供电，I/O 供电用 LDO4。微雪板启用内部上拉，通过 SD 状态命令判断移除，空槽定时重新探测。启动挂载支持 FAT32 和 exFAT，保留显式格式化操作。网页可用空间和镜像列表分别通过 `/storage/space` 和 `/storage/files` 查询，镜像目录为卡上的 `/jetkvm/images`。[TF 实现](../../components/jetkvm_virtual_media/jetkvm_virtual_media.c) · [槽位选择](../../components/jetkvm_virtual_media/CMakeLists.txt) |
| HDMI 与音频 | 共享 GPIO7/8 的 I²C 总线，由一个组件管理总线生命周期。将复位和可选 INT 按板型配置。桥板 X1 自带 27 MHz 时钟，可沿用现有 PLL 参数；P4 的 LDO3 仍需为本机 MIPI D-PHY 供电。复用 EDID、HPD、双通道 CSI、H.264 和 WebRTC，按 P4 修订核对色序。项目现有音频通道是 USB Audio，可独立验收，无需接桥板 H1 或板载 ES8311。[桥驱动](../../components/jetkvm_hdmi_bridge/jetkvm_hdmi_bridge.c) · [视频链路](../../components/jetkvm_video/README.md) · [音频链路](../../components/jetkvm_audio/README.md) |
| 无线与本地屏 | C5 使用 slot 1，CLK/CMD 为 GPIO18/19，D0–D3 为 GPIO14–17，EN 为 GPIO54。微雪板有线版与微雪板 Wi-Fi 版均启用 SPI 屏、背光和双键菜单。自制板方案选用 ST7789P3 SPI 屏，按键和屏控避开 C5 引脚；Wi-Fi 版另在屏上显示配网码和热点二维码。[自制板接线与验收](CUSTOM_BOARD_CHECKLIST.md) |

## 实施顺序与验收

| 阶段 | 台架操作 | 通过条件 |
| --- | --- | --- |
| 1. 建立基线 | 用微雪 `00_board_check` 记录硬件修订与内存，用 `04_ethernetbasic` 验证网口。确定 USB 转接接法和排线方向。 | 保存可重复的上电、串口下载和 DHCP 记录，并明确本机可用内存。 |
| 2. 有线无屏启动 | 增加微雪板型，断开采集桥、屏和 TF 卡，冷启动并从浏览器完成初始化。 | 能取得 IP、访问网页、重启后保留设置；两种原板型均可构建。 |
| 3. 键鼠与虚拟介质 | 先以 `02_sdmmc` 核对卡槽，再用项目固件验证 USB 枚举、键鼠及镜像。 | BIOS/UEFI 可用键盘，系统内鼠标可用；有卡可挂载并从已知可启动镜像引导，无卡可正常启动服务；USB 重连和重新插卡后能恢复。 |
| 4. HDMI 端到端 | 按接线表复核供电和复位，用 `01_i2c_tools` 或驱动读取 ID，依次验证 EDID、HPD、HDMI 锁定、CSI 出帧和浏览器解码。 | 先在 720p30 下取得色序正确的画面并同时操作键鼠；拔插 HDMI、重启被控机后画面可恢复。再分别记录 1080p30、720p60 的实际帧率、丢帧、内存余量和持续运行结果。 |
| 5. 本地屏与发布 | 分别验证两版的双键菜单、背光和本地 HDMI 预览。 | 有线版显示 DHCP 地址，拔插网线后页面恢复；Wi-Fi 版完成屏上取码、热点和重连，并验证 C5 与 TF 并发。发布前核对各自的 OTA SKU。 |

按仓库规则，每个 PR 只处理一项改动。常规改动跑定向 integration / e2e；涉及内存或系统资源时加跑 `tools/combined_load/run.sh <bench>` 短测；发布、OTA 或泄漏风险改动跑 `tools/combined_load/run.sh <bench> --list=full` 及全量 integration / e2e。涉及 UI 的 PR 在描述中附上受影响状态的截图。[仓库规则](../../AGENTS.md) · [台架测试说明](../testing.md)

微雪例程编号以其开发板资料包为准。随包的硬件参考、BSP 和各外设例程可用来复核接线及配置。[硬件参考](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/docs/zh_CN/hw-reference/user-guide.md) · [ESP-IDF 例程](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/tree/main/examples/esp_idf)
