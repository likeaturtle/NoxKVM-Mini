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

微雪有线版已在 TC358743 V1.0 桥板上验证 1080p30 输入和浏览器出画。板载 Type-C 用于供电和串口，目标 USB 走 J2 或 P2。接线、USB 媒体排查和实测进度见[微雪硬件指南](docs/esp32-p4-nano-wifi6-db/README.md)与[交接文档](docs/esp32-p4-nano-wifi6-db/HANDOFF.md)。

## Tests

```sh
tools/run_all_tests.sh
```

Runs the host tests after `idf.py reconfigure`. See [testing](docs/testing.md) for the device test suites.

## License

JetKVM's code is licensed under [MIT](LICENSE). Third-party notices are in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
