<div align="center">

![JetKVM Mini](docs/assets/banner.png)

Firmware for the JetKVM Mini, a KVM-over-IP device built on the ESP32-P4.

[![Tests](https://img.shields.io/github/actions/workflow/status/jetkvm/mini/tests.yml?branch=main&style=flat-square&label=tests)](https://github.com/jetkvm/mini/actions/workflows/tests.yml)
[![License](https://img.shields.io/github/license/jetkvm/mini?style=flat-square)](LICENSE)

[Website](https://jetkvm.com) &bull;
[Docs](https://jetkvm.com/docs/devices/jetkvm-mini) &bull;
[Hardware](#hardware) &bull;
[Build](#build-and-flash) &bull;
[微雪板烧录指南](#waveshare-flash) &bull;
[微雪板无线配网](#waveshare-wifi-setup) &bull;
[Testing](docs/testing.md) &bull;
[Security](SECURITY.md)

</div>

---

Plug the Mini into a computer's HDMI and USB ports, and control that computer from a browser: see its screen, type, click and boot it from a disk image, from anywhere on your network or through JetKVM Cloud.

## Features

- **Video and sound**: HDMI capture up to 1080p30 or 720p60 and the computer's audio, streamed to the browser over WebRTC.
- **Keyboard and mouse**: the Mini is a USB keyboard and mouse to the computer, so it works in the BIOS and before any OS starts.
- **Virtual media**: mount a disk or CD-ROM image from the TF card or from a URL, and boot the computer from it.
- **The JetKVM web UI**: the same UI as [JetKVM](https://github.com/jetkvm/kvm), served from the device.
- **Remote access**: JetKVM Cloud and Tailscale, plus MQTT for home automation.
- **Hotspot mode** (Mini W): where there is no network to join, the Mini W hosts its own Wi-Fi network.
- **Local discovery**: the Mini answers to `<hostname>.local` and advertises itself as `_jetkvm._tcp` (Bonjour/DNS-SD), with TXT records for its device ID, setup state and firmware version.
- **OS Services**: with the OS Services companion installed on the computer, the Mini can show its desktop at higher resolutions and share a terminal, the clipboard and file drops.
- **Signed updates**: firmware updates over the air, verified against a GPG signature.

## Hardware

<table>
<tr>
<td align="center"><img src="docs/assets/jetkvm-mini-back.webp" alt="Back of the JetKVM Mini: Ethernet, HDMI and two USB-C ports" width="400"><br><b>JetKVM Mini</b>: wired, IP101 Ethernet</td>
<td align="center"><img src="docs/assets/jetkvm-mini-w-back.webp" alt="Back of the JetKVM Mini W: two USB-C ports and HDMI" width="400"><br><b>JetKVM Mini W</b>: Wi-Fi, an ESP32-C5 over SDIO</td>
</tr>
</table>

Both have a full-size HDMI input (TC358743, up to 1080p30 or 720p60), a 240×240 display and a TF card slot. The USB-C port marked with a monitor goes to the computer for keyboard, mouse and virtual media; the EXT port takes power or an extension. Either port can power the Mini. See [hardware variants](docs/hardware-variants.md) for wiring and Wi-Fi setup, and the [JetKVM Mini docs](https://jetkvm.com/docs/devices/jetkvm-mini) for using it.

## Build and flash

Requires [ESP-IDF 6.0.2](https://docs.espressif.com/projects/esp-idf/en/v6.0.2/esp32p4/get-started/) and Node.js 22.

Build the web UI:

```sh
cd frontend/jetkvm-ui
HUSKY=0 npm ci
npm run build:device -- --outDir dist-p4
cd ../..
```

Build and flash the firmware for your variant:

```sh
# Ethernet
idf.py -B build-ethernet -DJETKVM_BOARD_VARIANT=ethernet build
idf.py -B build-ethernet -p /dev/ttyACM0 flash monitor

# Wi-Fi
idf.py -B build-wifi -DJETKVM_BOARD_VARIANT=wifi build
idf.py -B build-wifi -p /dev/ttyACM0 flash monitor
```

On the original Mini, open the address shown on the display.

<a id="waveshare-flash"></a>

### 微雪 ESP32-P4-NANO-WIFI6-DB 烧录指南

微雪板同样使用 ESP-IDF 6.0.2 和 Node.js 22。从源码构建时，先按本节开头的命令构建 Web UI，再回到项目根目录。

| 版本 | 构建目录 |
| --- | --- |
| 有线版 | `build-waveshare-ethernet` |
| 无线版 | `build-waveshare-wifi` |

用支持数据传输的 USB 线连接开发板的 Type-C 口。选择对应版本执行下面的构建和烧录命令，将 `/dev/cu.usbmodemXXXX` 替换为实际串口。已有对应构建产物时，可直接运行该版本的第二条命令。

```sh
# 有线版
idf.py -B build-waveshare-ethernet -DJETKVM_BOARD_VARIANT=waveshare_ethernet build
idf.py -B build-waveshare-ethernet -p /dev/cu.usbmodemXXXX flash monitor

# 无线版
idf.py -B build-waveshare-wifi -DJETKVM_BOARD_VARIANT=waveshare_wifi build
idf.py -B build-waveshare-wifi -p /dev/cu.usbmodemXXXX flash monitor
```

**查看有线版 IP。** 将网线接入启用了 DHCP 的网络，在串口日志中找到 `ETH Got IP:` 后的设备 IP，然后在同一局域网的浏览器中打开该地址。

微雪板有线版和微雪板 Wi-Fi 版共用同一套 240×240 ST7789P3 SPI 屏和双键接线，针位见[下方接线表](#waveshare-screen-buttons)。两版均在 TC358743 V1.0 外接桥板上验证了 1080p30 输入和浏览器出画。板载 Type-C 用于供电和串口，目标 USB 走 J2 或 P2。12 月 11 日合入上游后，提交 `b29ef72` 修正了微雪 TF 检卡路径，微雪板有线版已通过空闲热插拔和上传中拔卡后的写入恢复测试。两版的带卡冷启动及微雪板 Wi-Fi 版的热插拔仍待实测。[微雪硬件指南](docs/esp32-p4-nano-wifi6-db/README.md) · [交接与验证记录](docs/esp32-p4-nano-wifi6-db/HANDOFF.md)

自制衍生板规划为一张 PCB、两种装配，均集成 TC358743、240×240 SPI 屏和两枚菜单键。有线版留空 C5 并使用 IP101，Wi-Fi 版装 C5 并预留 P4 经 SDIO 自动首刷的电路。两种自制板的专用固件和实板验收仍待完成。[自制板硬件调整清单](docs/esp32-p4-nano-wifi6-db/CUSTOM_BOARD_CHECKLIST.md)

<a id="waveshare-screen-buttons"></a>

### 微雪板有线版与 Wi-Fi 版的屏幕和按键接线

两版共用以下排针。断电后，按屏幕模组的丝印逐根接线。`P1-12` 表示 P1 排针的第 12 脚。接线前请确认模组支持 3.3 V 供电，且 BL 接受高电平有效的 3.3 V 调光信号。若 BL 是背光 LED 供电脚，应按模组规格接背光驱动。[微雪官方排针图](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/assert/Header.webp)

| 屏幕丝印 | 微雪板排针 | 板端信号 | 用途 |
| --- | --- | --- | --- |
| BL | P1-12 | GPIO4 | 背光 PWM |
| CS | P1-16 | GPIO22 | SPI 片选 |
| DC | P1-13 | GPIO20 | 数据／命令选择 |
| RST | P1-15 | GPIO21 | 屏幕复位 |
| SDA | **P2-9** | GPIO3 | SPI 数据（MOSI） |
| SCL | P1-11 | GPIO5 | SPI 时钟（SCLK） |
| VCC | P1-1 | 3V3 | 屏幕电源 |
| GND | P1-14 | GND | 屏幕地线 |

**两枚常开按键只需接信号和地。** 固件已启用 ESP32-P4 内部上拉，按下时信号脚接地。两键可共用 P1-9 这根地线。

| 按键 | 触点一端 | 触点另一端 |
| --- | --- | --- |
| SW2 | P2-15（GPIO47） | P1-9（GND） |
| SW3 | P1-7（GPIO23） | P1-9（GND） |

**开发板排针方向。** 按图将 USB-C 口朝上，左侧双排针为 P1，右侧为 P2。屏幕的 SDA 接右侧 GPIO3，SCL 接左侧 GPIO5。

![微雪 ESP32-P4-NANO-WIFI6-DB 正面及 P1、P2 排针信号](docs/esp32-p4-nano-wifi6-db/gpio-header-pinout.jpg)

**屏幕针脚方向。** 如图将排针朝上，面向显示面时最左侧为 1 脚 GND，最右侧为 8 脚 BL。翻到背面后，从左到右的顺序与上方接线表一致。

![GoldenMorning 1.54 英寸 ST7789 屏幕的正反面、尺寸和 8 针定义](docs/esp32-p4-nano-wifi6-db/goldenmorning-st7789-pinout.jpg)

<a id="waveshare-wifi-setup"></a>

### 微雪 Wi-Fi 版首次配网（蓝牙 BLE）

**先确认六位配网码从哪里取。** 微雪板 Wi-Fi 版正式固件从外接 SPI 屏取码。无屏台架可用带 `+codelog` 后缀的测试固件，它在 Type-C 串口的 `Wi-Fi setup code:` 后打印固定码 `246810`。若有该测试固件，可直接按下方步骤配网；从源码构建时使用独立目录：

```sh
idf.py -B build-waveshare-wifi-bench -DJETKVM_BOARD_VARIANT=waveshare_wifi -DJETKVM_WIFI_SETUP_LOG_CODE=1 build
idf.py -B build-waveshare-wifi-bench -p /dev/cu.usbmodemXXXX flash monitor
```

正式固件生成随机六位码，仅在配网客户端通过 BLE 连接后显示在设备本地屏幕上，串口不会输出该码。已联网时可从屏幕菜单选择 `Set up Wi-Fi` 重新配网。已有 Wi-Fi 凭据的设备会自动尝试重连。[测试版与正式版的配网差异](docs/esp32-p4-nano-wifi6-db/HANDOFF.md#微雪-wi-fi-测试版与正式版)

1. 接好 C5 外接天线，打开电脑蓝牙，将开发板放在电脑旁。首次启动后，在串口找到 `Wi-Fi setup: connect to BLE device JetKVM_XXXXXX`，记下实际设备名。
2. 用 Mac 或 PC 上支持 Web Bluetooth 的 Chrome 打开配网页，点击 **Connect to device**，在浏览器弹出的列表中选择与串口同名的设备。无需先在系统蓝牙设置里配对。[打开 JetKVM 无线配网页](https://jetkvm.com/wireless)
3. 按提示输入六位配网码，再选择要加入的 Wi-Fi 并输入路由器密码。串口出现 `Wi-Fi connected: <IP> gateway ...` 后，在同一局域网用浏览器打开 `http://<IP>/` 进入 KVM 主界面。

若网页一直停在 **Connecting**，先核对天线连接、将板子移近电脑，再刷新页面重试。串口反复出现 `supervision timeout` 表示 BLE 连接超时，此时应先排查蓝牙链路。

**自建配网页（可选）。** 可以自行实现静态网页，在 Mac 的 `localhost` 使用，或部署到自己的 HTTPS 域名。由用户点击授权 Web Bluetooth，页面通过 BLE 与设备建立乐鑫 Security 1 会话，再发送 Wi-Fi 凭据并查询入网状态。页面提示用户输入设备提供的六位码，沿用固件的生成与换码规则。仓库中的 Python 客户端可作为协议参考。[BLE 配网客户端](tools/e2e/ble_setup_client.py) · [Web Bluetooth 浏览器要求](https://developer.chrome.com/docs/capabilities/bluetooth)

## Tests

```sh
tools/run_all_tests.sh
```

Runs the host tests after `idf.py reconfigure`. See [testing](docs/testing.md) for the device test suites.

## License

JetKVM's code is licensed under [MIT](LICENSE). Third-party notices are in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
