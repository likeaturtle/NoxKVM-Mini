# 微雪 ESP32-P4-NANO-WIFI6-DB 后续移植交接

截至 2026-12-09，微雪板已跑通有线无屏启动、网页首次设置入口和 TF 卡挂载。**完整 KVM 尚缺两项核心验收：被控电脑通过 USB 接收键鼠和虚拟介质，以及浏览器收到 TC358743 的 HDMI 画面。** 建议下一次先验证目标 USB，可以沿用当前固件，且能在引入视频缓冲和桥板接线之前分清问题来源。对照范围包括原有线 Mini 的通用功能，以及原 Mini W 独有的 C5 无线功能。[原项目功能表](../../README.md) · [原板差异](../hardware-variants.md)

## 从哪里继续

| 项目 | 交接值 |
| --- | --- |
| 仓库与提交 | 本机 `/Users/fujd/Desktop/NoxKVM-Mini`，分支 `main`。原项目基线 `e7bb5df`；有线无屏 `b7e07eb`；TF 卡 `7250312`。交接时两个功能提交均在本地，换机器或只从远端克隆时先确认能找到这两个提交。 |
| 有线构建 | `waveshare_ethernet` → `build-waveshare-ethernet/`，OTA SKU 为 `waveshare-p4-nano-wifi6-db-ethernet`。旧选项 `waveshare_nano_wifi6_db` 兼容。 |
| 无线构建 | `waveshare_wifi` → `build-waveshare-wifi/`，SKU 为 `waveshare-p4-nano-wifi6-db-wireless`。两版共用 ESP-IDF 6.0.2、仓库补丁和 Web UI。命令见[移植方案](README.md)。 |
| 实板与镜像 | P4 v3.2，16 MB Flash，32 MB PSRAM 实测 200 MHz。两次开发镜像版本字符串均为 `0.5.0-p4.1`；辨认 TF 版可看串口是否出现 `TF images storage ready`。应用约 3.96 MiB，6 MiB OTA 槽余 34%。 |
| 台架 | 上次 Type-C 串口为 `/dev/cu.usbmodem5CF71854461`，网口 DHCP 地址为 `192.168.66.217`。重新接板后以串口 `ETH Got IP` 为准。Type-C 用于调试，J2 Type-A 用于后续目标 USB 联机。 |
| 硬件资料 | 本机微雪例程目录为 `/Users/fujd/Desktop/ESP32-P4-NANO-WIFI6-DB/examples/esp_idf/`。用户指定的 TC358743XBG 桥板有 15、20、22 针座，当前方案用 15PIN。逐针接线和复位方案见[移植方案](README.md)与[用户提供的桥板原理图](tc358743-schematic.png)。 |

## 可复用的实测结果

- **网络与网页。** 第一版串口报告 `Ethernet, headless`，约 4.7 秒取得 IPv4；浏览器实际渲染了 `/welcome` 的欢迎页和首次设置入口。启用 TF 后再次启动，约 6.7 秒取得 IPv4。已有记录到首次设置入口为止。
- **TF 与 HTTP。** 实卡在 SDMMC slot 0、4 位、40 MHz 下完成挂载，容量 31,914,983,424 字节。镜像目录为卡上的 `/jetkvm/images`。`GET /storage/space` 返回已用 141,836,288 字节、可用 31,757,516,800 字节；`GET /storage/files` 返回 HTTP 200 和空列表。当前固件还记录了设备端 USB 驱动就绪，被控电脑的枚举另行验收。
- **回归。** 原有线、原 Wi-Fi、微雪有线和微雪 Wi-Fi 均已编译通过。用固件的 OTA 匹配函数读取四份实际应用镜像，4 个同 SKU 组合通过，12 个跨 SKU 组合均被拒绝。使用旧 SKU 的微雪设备需通过串口刷入新版有线固件，后续可按新 SKU 走 OTA。虚拟介质主机测试、板型映射检查和启动／恢复出厂路径主机测试已有通过记录。微雪整机 integration、浏览器 e2e、综合负载和真机 OTA 都待跑。[构建步骤](../../README.md#build-and-flash) · [台架测试说明](../testing.md)

## 确认还需要改代码的部分

| 功能 | 当前缺口 | 下一项改动与验收 |
| --- | --- | --- |
| HDMI 桥与 CSI 输入 | 微雪的 `JETKVM_BOARD_HAS_HDMI_CAPTURE` 为假。原驱动写死 SDA/SCL 为 GPIO2/5、RST/INT 为 GPIO32/33，独占创建 I²C 总线，配置并读取 INT。微雪 J3 使用共享 SDA/SCL GPIO7/8，CSI_IO0 只有上拉。 | 先断电核对 15 针线序和复位引线，测 I²C 空闲电平。将引脚、共享总线、开漏复位、可选 INT 按板配置。GPIO32 → CAM_GPIO 是拟议飞线，接线情况待确认。X1 由桥板 3.3 V 供电；保留 P4 D-PHY 的 LDO3。先在 100 kHz 从 7 位地址 `0x0F` 稳定读出芯片 ID，再验证写 EDID、拉起 HPD 和输入时序锁定。[寄存器与原板引脚](../../components/jetkvm_hdmi_bridge/tc358743_regs.h) · [桥初始化](../../components/jetkvm_hdmi_bridge/jetkvm_hdmi_bridge.c) |
| 无屏 HDMI 视频 | 启动流程跳过视频缓冲预留、视频任务、接收／编码统计和 EDID、主机显示空闲及视频休眠控制。原视频任务还会创建本地预览队列和任务；关闭屏幕按键配置时反而会启动 SW3 模式键任务，微雪会继承原有线板 GPIO23。 | 分开控制采集、本地预览与按键，再启用视频缓冲。桥板缺失或 HDMI 信号中断时网口和网页仍需可用。按 CSI 帧 → H.264 → 浏览器 WebRTC 的顺序验证 720p30 色条与色序，再测 1080p30、720p60、EDID 切换、休眠唤醒、拔线重锁、截图和统计。记录实际帧率、丢帧和最大连续 PSRAM 空间。[启动入口](../../main/main.c) · [视频任务](../../components/jetkvm_video/jetkvm_video.c) · [P4 CSI 驱动](../../components/p4_csi_capture/p4_cam_ctlr_csi.c) |
| C5 Wi-Fi、BLE 配网和热点（原 Mini W） | 有线固件停用 ESP-Hosted，无线固件启用 C5 和 Wi-Fi Remote。微雪 C5 的 slot 1 为 CLK18、CMD19、D0–D3 为 GPIO14–17、EN54。原 Mini W 的 SDIO 引脚和自动刷 C5 的 BOOT 控制不适用；微雪 GPIO7 用作 SDA。原版 BLE 配对码和热点凭据依赖本地屏。 | 先核对 C5 从机版本、SDIO 接收模式和下载连线，无线固件跳过原 Mini W 的 C5 自动刷写。设计可实际操作的无屏配网／找回入口，验证 STA、断网重连、热点进出、BLE 配对及 C5 slot 1 与 TF slot 0 并发。可参考微雪 `03_wifistation`、`08_eth2ap`。[板型定义](../../components/jetkvm_board_config/include/jetkvm_board_config.h) · [C5 启动和配网](../../components/jetkvm_c5_wifi/jetkvm_c5_wifi.c) · [原从机固件](../../components/jetkvm_c5_wifi/firmware/README.md) |
| 本地屏与按键（选配） | 原板使用 SPI 屏；Mini W 还有本地菜单、热点二维码和按键交互。微雪当前有意无屏运行，屏幕能力、启动画面和状态任务均关闭。 | 若后续需要本地 UI，先确定实物 DSI 面板、背光和触摸型号，再用微雪 `06_Displaycolorbar`、`07_lvgl_demo_v9` 验证。适配状态、预览、配网和恢复流程，并保留拔屏启动回归。无屏 KVM 可先独立交付。[板级网络与显示](../../components/jetkvm_board_network/jetkvm_board_network.c) · [原屏组件](../../components/jetkvm_screen/README.md) |
| 发布和综合负载工具 | 板型已有独立 SKU，台架构建映射已加入微雪。发布脚本默认打包原板，显式传入 `--include-waveshare` 会同时打包微雪两种 SKU；综合负载运行器按板型目录读取 `criteria.jsonc`、`known-failures.jsonc`，仓库只提供原两板目录。 | 发布前验证升级源能按两种 SKU 分发微雪镜像，并在实板分别验证同 SKU 升级。跑综合负载前补齐微雪判定文件并按实测建立阈值；直接套原板视频阈值会掩盖当前功能差异。[发布脚本](../../tools/release_r2.sh) · [发布配置测试](../../tools/tests/test_release_configuration.py) · [台架构建映射](../../tools/combined_load/runner/build.mjs) · [负载运行入口](../../tools/combined_load/runner/run.mjs) |

## 已有实现，仍缺微雪实板验收

| 验收对象 | 台架操作与通过条件 |
| --- | --- |
| **目标 USB、BIOS 键鼠** | 先核对 J2 的 VBUS 隔离或供电切换，避免与被控电脑 5 V 并联。Type-C 继续看日志，用被控机枚举结果核对 HID；浏览器发键进入 BIOS/UEFI，验证键盘、绝对／相对鼠标、USB 重连、宏和唤醒。已见的 `driver=1 hid=1` 只覆盖设备端启动。微雪 `11_usb_extend_screen` 可辅助定位设备模式。[USB 复合设备](../../components/jetkvm_usb_hid/README.md) |
| **TF 插拔与写入** | 用测试卡验证无卡冷启动后网页可达、插卡自动出现、拔卡清理状态、换卡后容量和列表更新。微雪通过 CMD13 判断移除，连续两次失败才清理，空槽约每 5 秒重试。上传一个已知镜像，核对文件大小及内容，覆盖中断续传和传输中拔卡。另用可清空的卡测试无文件系统和显式格式化；日常卡不参与擦写测试。[TF 驱动](../../components/jetkvm_virtual_media/jetkvm_virtual_media.c) · [热插拔测试](../../tools/integration/tests/tf_card_hotplug.test.mjs) |
| **虚拟介质端到端** | 通过网页挂载 TF 镜像，在被控机确认 MSC 枚举、容量和内容，并从已知可启动的镜像引导。分别测磁盘／光驱、卸载重挂、URL 镜像和内置安装盘；用可丢弃磁盘镜像检查写入与同步。同步使用键鼠以验证 USB 复合接口。[虚拟介质实现](../../components/jetkvm_virtual_media/README.md) |
| **USB 音频、摄像头、OS Services** | 原音频走 USB Audio，主机声音经 Opus 到浏览器，浏览器麦克风反向到主机。UVC 将浏览器摄像头画面送给被控机；这两条路径均可在 HDMI 之前验收。安装配套 OS Services 后测高分辨率桌面、终端、剪贴板和文件传输。校验重新枚举后的恢复。[音频](../../components/jetkvm_audio/README.md) · [摄像头](../../components/jetkvm_camera/) · [OS Services](../../components/jetkvm_os_services/) |
| **网页设置、有线网络和恢复** | 完成首次设置并重启，核对密码与网络配置持久化。测试网线拔插、DHCP 续租、静态地址、IPv6、mDNS、时钟同步、HTTPS、Wake-on-LAN。使用可重置台架验证无屏恢复出厂和重新进入设置。优先跑设置重启、USB 和网络的定向用例。[网络设置](../../components/jetkvm_network_settings/) · [真机集成用例](../../tools/integration/tests/) |
| **远程访问与控制接口** | 在测试账号／环境验证 JetKVM Cloud 注册与远程 WebRTC、Tailscale 接入和仅限 Tailscale 模式的恢复、MQTT 状态及控制。核对 API token 权限、JSON-RPC、MCP；截图及远程视频在 HDMI 出帧后验收。无屏情况下应验证掉线后的本地找回路径。[API 说明](../api.md) · [云端服务](../../components/jetkvm_cloud_service/) · [Tailscale](../../components/jetkvm_tailscale/) |
| **OTA 和稳定性** | 在测试更新源验证微雪同 SKU 升级、错误 SKU／签名拒绝、首次启动确认和回滚。此前烧录用的是串口。接入视频后记录内存余量、重复连接及 HDMI／USB 重连后的资源回收，最后跑视频＋音频＋TF 传输并发。[OTA](../../components/jetkvm_ota/) · [测试分层](../testing.md) |

## 新对话从哪一步开始

1. **先保留现有基线。** 确认能找到提交 `7250312`，通过当前 DHCP 地址复查 `/storage/space` 和 `/storage/files`。测试台架用独立的 `tools/benches/<name>.env`，填微雪 SKU、实际 URL 及被控机 SSH；仓库只有[示例](../../tools/benches/example.env)。设备测试运行器可能重刷固件或更改测试设置，先核对目标和测试卡。
2. **第一项交付选 USB 键鼠＋TF 镜像引导。** 需要被控电脑、已核对供电的目标 USB 转接线和可启动测试镜像。证据以被控机枚举、BIOS 键鼠操作和真实引导结果为准。没有目标 USB 连线时可先做 TF 实体插拔、上传校验和网页设置持久化。
3. **下一项单独做 HDMI。** 带上本目录的桥板原理图，先确认 15PIN 接线和复位，再做 I²C 芯片 ID；首次提交以无屏模式下浏览器稳定收到 720p30 画面为目标。最后分别补无线、选配屏及发布工具。
4. **按变更选择回归。** 常规 PR 跑定向 integration／e2e，内存及系统资源变更加跑短版 combined load，发布、OTA 或泄漏风险变更跑完整负载和全量 integration／e2e。记录固件提交、硬件连接、输入模式、串口关键行及被控机或浏览器观测结果。[仓库规则](../../AGENTS.md) · [测试命令和环境要求](../testing.md)
