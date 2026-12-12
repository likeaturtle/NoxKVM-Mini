# 微雪 ESP32-P4-NANO-WIFI6-DB 后续移植交接

本文的台架实测来自微雪板，设计清单中的新 PCB 称为衍生板，引用 upstream 的 JetKVM Mini / Mini W 时称为原板。后续提示词可直接使用“微雪板 Wi-Fi 版”或“衍生板有线版”等称呼。[仓库板型称呼](../../AGENTS.md#板型称呼)

2026-12-10，微雪有线版已在用户的 TC358743 V1.0 桥板上锁定 1920×1080、30 Hz 输入，用户确认浏览器出画。微雪 Wi-Fi 测试版已启用同一条采集路径，实板在开机约 8.6 秒锁定 1920×1080、30 Hz 输入，随后自动重连已保存的 Wi-Fi，用户确认在浏览器中看到被控电脑的画面。目标 USB 的主机枚举、键鼠、虚拟介质和音视频仍待端到端验收。外接 Type-C 母座已核对原理图，尚无接线实测记录。[硬件接线与排查](README.md)

## 从哪里继续

2026-12-11 已确认，后续有线版和 Wi-Fi 版都要启用本地屏幕、背光和 SW2/SW3 双键菜单。现有微雪实板记录对应无屏固件，微雪板有线版现已按[排针接线表](README.md#wired-spi-screen)启用屏幕、背光和双键菜单，待实板验收。微雪板 Wi-Fi 版仍待屏幕和按键适配。自制共板方案采用 240×240 ST7789P3 SPI 屏，两版共用接线，具体引脚以定版网表为准。[自制板硬件调整清单](CUSTOM_BOARD_CHECKLIST.md)

| 项目 | 交接值 |
| --- | --- |
| 仓库与提交 | 本机 `/Users/fujd/Desktop/NoxKVM-Mini`，分支 `main`。原项目基线 `e7bb5df`；有线无屏 `b7e07eb`；TF 卡 `7250312`。微雪有线 HDMI 修复提交为 `389f9c4`（启用微雪有线版的 TC358743 HDMI 采集）。 |
| 有线构建 | `waveshare_ethernet` → `build-waveshare-ethernet/`，OTA SKU 为 `waveshare-p4-nano-wifi6-db-ethernet`。旧选项 `waveshare_nano_wifi6_db` 兼容。 |
| 无线构建 | `waveshare_wifi` → `build-waveshare-wifi/`，SKU 为 `waveshare-p4-nano-wifi6-db-wireless`。两版共用 ESP-IDF 6.0.2、仓库补丁和 Web UI。命令见[移植方案](README.md)。 |
| 实板与镜像 | P4 v3.2，16 MB Flash，32 MB PSRAM 实测 200 MHz。12 月 10 日通过串口在 `ota_0`（`0x10000`）写入有线应用并校验通过。版本字符串沿用 `0.5.0-p4.1`，可用启动日志中的 ELF SHA256 前缀 `65aa79c67` 区分旧版 `d4497dbc9`。应用 4,315,632 字节，6 MiB OTA 槽余 31%。 |
| 台架 | 上次 Type-C 串口为 `/dev/cu.usbmodem5CF71854461`，12 月 10 日网口 DHCP 地址为 `192.168.66.254`，12 月 11 日微雪板有线版 TF 复验地址为 `192.168.66.217`。重新接板后以串口 `ETH Got IP` 为准。Type-C 用于调试，J2 Type-A 和 P2 引出同一组目标 USB 数据线。 |
| 硬件资料 | 本机微雪例程目录为 `/Users/fujd/Desktop/ESP32-P4-NANO-WIFI6-DB/examples/esp_idf/`。用户指定的 TC358743XBG 桥板有 15、20、22 针座，当前方案用 15PIN。逐针接线和复位方案见[移植方案](README.md)与[用户提供的桥板原理图](tc358743-schematic.png)。 |

<a id="upstream-tf"></a>

## 12 月 11 日上游合并与 TF 修正

本地从 `80898f4` 快进到合并提交 `d856aee`，纳入 upstream 至 `b602865` 的 33 个非合并提交。核对后，自制板清单中的 GPIO、供电、启动绑带和接口可沿用。网口改动涉及 IPv6 组播过滤，USB HID 调整了逻辑接口；EDID 标识和 OS Services 的无 HDMI 源捕获更新沿用现有 TC358743 检测路径。首板复验时关注 HDMI 源插拔、BIOS 键盘及两种鼠标模式。

**需随构建带入的 TF 修正。** `e21d320` 在每条 SD 命令前检查卡是否存在。原 Mini 读独立检测脚，微雪版则用 CMD13：初始化阶段还没有可查询的卡对象，登记卡对象后 CMD13 又会进入同一事务回调。修正提交 `b29ef72` 将事务前检卡限定到有检测脚的板型。微雪两版继续独立轮询 CMD13，GPIO45 保持低有效卡电源使能，写入保留每事件 3 秒超时上限。[TF 驱动](../../components/jetkvm_virtual_media/jetkvm_virtual_media.c)

**验证范围。** 新增回归检查修正前失败、修正后通过，虚拟介质主机测试通过。已按原 Mini 和微雪的有线、Wi-Fi 四种配置交叉编译 TF 驱动。12 月 11 日在微雪板有线版复验时再次运行了检卡回归脚本，两种检卡路径均通过。[回归检查](../../components/jetkvm_virtual_media/tests/test_exfat_direct_io.py) · [主机测试入口](../../components/jetkvm_virtual_media/tests/run_static_test.sh)

### 微雪板有线版 TF 实测（2026-12-11）

设备 `192.168.66.217` 报告 SKU 为 `waveshare-p4-nano-wifi6-db-ethernet`，固件版本为 `0.5.0-p4.1`。诊断包中的 ELF SHA-256 与本地 `build-waveshare-ethernet/jetkvm-mini.elf` 一致，均为 `b42dc4f428007e609851d8b38bddd46f57783d80ef6320f897f6966cf19ce8f3`。测试从设备已通电且卡已挂载的状态开始。

| 操作 | 实测结果 |
| --- | --- |
| 空闲时拔出 TF 卡，再插回原卡 | 空槽时 `GET /storage/space` 和 `GET /storage/files` 均返回 HTTP 409，`GET /device/status` 返回 200。插回后两个存储接口自动恢复 200。上传 256 KiB 文件并核对目录大小，删除后连续六次查询均与拔卡前一致。 |
| 上传 512 MiB 测试文件期间拔卡 | 客户端已发送 222,298,112 字节时收到 HTTP 500 和 `Failed to write upload data`。空槽时容量和目录接口均返回 409，设备状态接口返回 200。 |
| 写入中断后插回原卡 | 自动挂载后，镜像目录中有一个 0 字节的 `.img.incomplete` 文件。随后成功上传新的 2 MiB 文件，目录大小为 2,097,152 字节。设备运行时间从测试前的 1,086 秒增至 1,480 秒，全程无重启。 |

删除恢复测试文件和中断残留后，镜像目录恢复为空，已用空间恢复至 141,836,288 字节，可用空间恢复至 31,757,516,800 字节，均与测试前一致。

## 微雪 Wi-Fi 测试版与正式版

截至 2026-12-10，两项实板修复都已进入 `waveshare_wifi` 共用源码。Wi-Fi 正式版应在包含下列修复的源码上完成屏幕和按键适配后构建。若发布分支较旧，先核对并补入这两项修复。

| 要带入正式版的修复 | 测试版实板结果 |
| --- | --- |
| `eb57d79` 将 P4 的 SDIO 接收模式改为 streaming，匹配板载 C5。 | C5 从机版本为 2.12.9。启动日志显示 `SDIO mode: slave: streaming, host: streaming`，随后 BLE 配网成功，重启后能自动重连已保存的 Wi-Fi。 |
| `945ee84` 为微雪 Wi-Fi 版启用 TC358743 采集，复用有线版的桥片配置。 | 自制 V1.0 桥板经 J3 锁定 1080p30，用户确认浏览器通过 Wi-Fi 出画。 |

| 同一提交的构建差异 | 当前测试固件 | 正式固件 |
| --- | --- | --- |
| 配网码与串口 | `JETKVM_WIFI_SETUP_LOG_CODE=1`，固定六位码 `246810`，启动 BLE 配网时将码打印到串口。 | `JETKVM_WIFI_SETUP_LOG_CODE=0`，按现有流程生成随机六位码。串口可提示 BLE 设备名，配网码仅在配网客户端连接后由本地屏显示。 |
| 版本与发布 | 当前为 `0.5.0-p4.1+codelog`。发布脚本会拒绝含配网码日志的镜像。 | 相同基础版本为 `0.5.0-p4.1`。两版 OTA SKU 均为 `waveshare-p4-nano-wifi6-db-wireless`，OTA 版本排序忽略 `+codelog`。 |

当前测试镜像的 USB Serial/JTAG 默认调试、内存跟踪、视频调参和模拟云服务均关闭。C5 和 HDMI 修复均独立于这些台架选项。[无线默认配置](../../sdkconfig.waveshare_wifi.defaults) · [配网码实现](../../components/jetkvm_c5_wifi/jetkvm_c5_wifi.c) · [发布配置检查](../../tools/release_config.py)

**旧镜像识别。** 本机 12 月 9 日生成的 `build-waveshare-wifi/jetkvm-mini.bin` 仍使用 packet 模式，并关闭了 HDMI 采集。12 月 10 日验证通过的是 `build-waveshare-wifi-bench/jetkvm-mini.bin`。切换正式版时应从修复后的源码重新构建，基础版本号和 SKU 均不足以识别这两项修复。

### 接入屏幕与按键后的正式版验收

1. 按实际面板和按键接线配置微雪板型，接入现有屏幕配网状态和菜单回调。原 Mini W 的 SW3 使用 GPIO17，微雪板已将该脚用于 C5 的 SDIO D3，按键需按实物另行映射。[板型引脚](../../components/jetkvm_board_config/include/jetkvm_board_config.h) · [菜单回调](../../main/main.c)
2. 用正式配置在测试板验证首次配网和按键菜单重新配网。BLE 客户端连接后屏上出现随机码，断开后屏上收起；同一离线期间重新连接沿用当期码，累计输错三次触发现有换码流程，联网后再次离线配网会重新发码。核对整个过程的串口日志均无六位码。固定码和串口打印仅用于台架，屏幕与按键适配沿用现有正式版生成、显示和换码条件。[配网实现](../../components/jetkvm_c5_wifi/jetkvm_c5_wifi.c) · [配网码日志回归测试](../../components/jetkvm_c5_wifi/tests/test_setup_code_log_static.py)
3. 在新构建目录核对正式镜像的版本与 SKU，按发布脚本执行配置和镜像检查；打包微雪 SKU 时使用 `--include-waveshare`。在实板复验 C5 双端 streaming、保存网络后的重启重连，以及接屏状态下自制桥板的 1080p30 浏览器出画。[镜像身份工具](../../tools/mini_image.py) · [发布脚本](../../tools/release_r2.sh)

## 合入上游前的实测结果

- **网络与网页。** 第一版串口报告 `Ethernet, headless`，约 4.7 秒取得 IPv4；浏览器实际渲染了 `/welcome` 的欢迎页和首次设置入口。启用 TF 后再次启动，约 6.7 秒取得 IPv4。本轮另已确认浏览器通过 WebRTC 收到 HDMI 画面。
- **TF 与 HTTP。** 实卡在 SDMMC slot 0、4 位、40 MHz 下完成挂载，容量 31,914,983,424 字节。镜像目录为卡上的 `/jetkvm/images`。`GET /storage/space` 返回已用 141,836,288 字节、可用 31,757,516,800 字节；`GET /storage/files` 返回 HTTP 200 和空列表。当前固件还记录了设备端 USB 驱动就绪，被控电脑的枚举另行验收。
- **HDMI。** 旧有线版在 WebRTC 已连接时仍跳过桥片初始化。修复后在 GPIO7/8 的 `0x0f` 地址读到芯片，256 字节 EDID 回读通过。该次冷启动约第 23 秒锁定 CSI，随后统计到 1064 个 P 帧、76 个 IDR 帧。GPIO32 至 CAM_GPIO 飞线的实际连接待确认。
- **目标 USB。** 后续只读查询 `/webrtc/stats` 时，`peerState=connected`，但 `usbHid.connected=false`、`usbHid.mounted=false`。设备报告 `audio.usbReady=true`、`audio.enabled=false`、`audio.streaming=false`、`audio.receivedPackets=0`。这是当次状态，尚未定位到具体线材或接口故障。[USB 媒体验证步骤](README.md#usb-media)
- **回归。** 本轮已构建并校验微雪有线镜像，视频主机测试与四板型启动／恢复测试通过。此前原有线、原 Wi-Fi、微雪有线和微雪 Wi-Fi 均已编译通过。用固件的 OTA 匹配函数读取四份实际应用镜像，4 个同 SKU 组合通过，12 个跨 SKU 组合均被拒绝。使用旧 SKU 的微雪设备需通过串口刷入新版有线固件，后续可按新 SKU 走 OTA。虚拟介质主机测试、板型映射检查和启动／恢复出厂路径主机测试已有通过记录。微雪整机 integration、浏览器 e2e、综合负载和真机 OTA 都待跑。[构建步骤](../../README.md#build-and-flash) · [台架测试说明](../testing.md)

## 确认还需要改代码的部分

| 功能 | 当前缺口 | 下一项改动与验收 |
| --- | --- | --- |
| C5 Wi-Fi、BLE 配网和热点 | 微雪 C5 的 slot 1 为 CLK18、CMD19、D0–D3 为 GPIO14–17、EN54。GPIO7 用作桥片 SDA，微雪固件跳过原 Mini W 的 C5 自动刷写。测试版已验证 BLE 配网和 Wi-Fi 重连，正式版的屏上取码与菜单操作待接屏验收。 | 按上节验收正式配网，再验证热点进出、断网找回及 C5 slot 1 与 TF slot 0 并发。可参考微雪 `03_wifistation`、`08_eth2ap`。[板型定义](../../components/jetkvm_board_config/include/jetkvm_board_config.h) · [C5 启动和配网](../../components/jetkvm_c5_wifi/jetkvm_c5_wifi.c) · [原从机固件](../../components/jetkvm_c5_wifi/firmware/README.md) |
| 两版本地屏与按键 | 微雪板有线版已启用 SPI 屏和双键菜单，微雪板 Wi-Fi 版仍关闭屏幕和按键。 | 在微雪板 Wi-Fi 版适配屏幕、映射两枚按键并启用 `CONFIG_JETKVM_SCREEN_BUTTONS`。两版均验收开机画面、双键导航、设备状态和 HDMI 本地预览，并保留拔屏启动回归。Wi-Fi 版另按上节验证屏上取码和菜单配网。[原屏组件](../../components/jetkvm_screen/README.md) |
| 发布和综合负载工具 | 板型已有独立 SKU，台架构建映射已加入微雪。发布脚本默认打包原板，显式传入 `--include-waveshare` 会同时打包微雪两种 SKU；综合负载运行器按板型目录读取 `criteria.jsonc`、`known-failures.jsonc`，仓库只提供原两板目录。 | 发布前验证升级源能按两种 SKU 分发微雪镜像，并在实板分别验证同 SKU 升级。跑综合负载前补齐微雪判定文件并按实测建立阈值；直接套原板视频阈值会掩盖当前功能差异。[发布脚本](../../tools/release_r2.sh) · [发布配置测试](../../tools/tests/test_release_configuration.py) · [台架构建映射](../../tools/combined_load/runner/build.mjs) · [负载运行入口](../../tools/combined_load/runner/run.mjs) |

## 已有实现，仍缺微雪实板验收

| 验收对象 | 台架操作与通过条件 |
| --- | --- |
| **有线 HDMI 扩展验收** | 已验证 1080p30 输入和浏览器出画。待验 720p30/60 色序、实际输出帧率、HDMI 拔插重锁、EDID 切换、休眠唤醒和持续负载。 |
| **目标 USB、BIOS 键鼠** | 先核对 J2 的 VBUS 隔离或供电切换，避免与被控电脑 5 V 并联。Type-C 继续看日志，用被控机枚举结果核对 HID；浏览器发键进入 BIOS/UEFI，验证键盘、绝对／相对鼠标、USB 重连、宏和唤醒。已见的 `driver=1 hid=1` 只覆盖设备端启动。微雪 `11_usb_extend_screen` 可辅助定位设备模式。[USB 复合设备](../../components/jetkvm_usb_hid/README.md) |
| **TF 插拔与写入** | 两版均待验证带卡冷启动和空槽启动后插卡。微雪板 Wi-Fi 版还需重复上述空闲拔卡、上传中拔卡和重插恢复流程，同时检查 slot 1 上的 C5 通信。微雪通过 CMD13 判断移除，连续两次失败才清理，空槽约每 5 秒重试。上传一个已知镜像，读回核对文件内容，并验证中断后续传同一文件。另用可清空的卡测试无文件系统和显式格式化；日常卡不参与擦写测试。[TF 驱动](../../components/jetkvm_virtual_media/jetkvm_virtual_media.c) · [热插拔测试](../../tools/integration/tests/tf_card_hotplug.test.mjs) |
| **虚拟介质端到端** | 通过网页挂载 TF 镜像，在被控机确认 MSC 枚举、容量和内容，并从已知可启动的镜像引导。分别测磁盘／光驱、卸载重挂、URL 镜像和内置安装盘；用可丢弃磁盘镜像检查写入与同步。同步使用键鼠以验证 USB 复合接口。[虚拟介质实现](../../components/jetkvm_virtual_media/README.md) |
| **USB 音频、摄像头、OS Services** | 原音频走 USB Audio，主机声音经 Opus 到浏览器，浏览器麦克风反向到主机。UVC 将浏览器摄像头画面送给被控机；这两条路径均可在 HDMI 之前验收。安装配套 OS Services 后测高分辨率桌面、终端、剪贴板和文件传输。校验重新枚举后的恢复。[音频](../../components/jetkvm_audio/README.md) · [摄像头](../../components/jetkvm_camera/) · [OS Services](../../components/jetkvm_os_services/) |
| **网页设置、有线网络和恢复** | 完成首次设置并重启，核对密码与网络配置持久化。测试网线拔插、DHCP 续租、静态地址、IPv6、mDNS、时钟同步、HTTPS、Wake-on-LAN。使用可重置台架验证无屏恢复出厂和重新进入设置。优先跑设置重启、USB 和网络的定向用例。[网络设置](../../components/jetkvm_network_settings/) · [真机集成用例](../../tools/integration/tests/) |
| **远程访问与控制接口** | 在测试账号／环境验证 JetKVM Cloud 注册与远程 WebRTC、Tailscale 接入和仅限 Tailscale 模式的恢复、MQTT 状态及控制。核对 API token 权限、JSON-RPC、MCP；截图及远程视频在 HDMI 出帧后验收。无屏情况下应验证掉线后的本地找回路径。[API 说明](../api.md) · [云端服务](../../components/jetkvm_cloud_service/) · [Tailscale](../../components/jetkvm_tailscale/) |
| **OTA 和稳定性** | 在测试更新源验证微雪同 SKU 升级、错误 SKU／签名拒绝、首次启动确认和回滚。此前烧录用的是串口。接入视频后记录内存余量、重复连接及 HDMI／USB 重连后的资源回收，最后跑视频＋音频＋TF 传输并发。[OTA](../../components/jetkvm_ota/) · [测试分层](../testing.md) |

## 新对话起点

微雪板有线版从带卡冷启动和空槽启动开始补测。微雪板 Wi-Fi 版使用包含 `b29ef72` 的固件，按有线版记录复测卡槽并检查 C5 通信。[TF 复验记录](#upstream-tf)自制板接屏后分别验收两种装配。

- **有线版**沿用 `389f9c4` 的 HDMI 基线。用双键进入状态页，核对屏上 IP 与 IP101 的 DHCP 地址一致。接入 HDMI 验证本地预览，拔插网线后核对屏幕联网状态与浏览器画面恢复。自制有线板用不贴装 C5 的样板完成此项验收。
- **Wi-Fi 版**从包含 `eb57d79` 和 `945ee84` 的微雪源码继续，按[正式版验收步骤](#接入屏幕与按键后的正式版验收)验证首次配网、菜单重新配网和 HDMI 出画。

有线版目标 USB 先确认走 J2 还是 P2 转接板、供电隔离和主机枚举。P2 外接母座使用 21（D+）、23（D−）、25（GND），详细焊接与 VBUS 处理见[接线表](README.md#p2-usb-c)。

真机集成、浏览器 e2e、短版综合负载与 OTA 仍待验证。台架配置填写当次设备 URL 与被控机信息，运行器可能重刷固件或调整设备设置。[台架示例](../../tools/benches/example.env) · [测试说明](../testing.md) · [仓库规则](../../AGENTS.md)
