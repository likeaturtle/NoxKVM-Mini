# Hardware variants

中文提示词中的“原板”“微雪板”“衍生板”按硬件来源区分；下表的构建参数适用于目前已有固件目标的原板和微雪板。[板型称呼](../AGENTS.md#板型称呼)

Select a board at configure time with `-DJETKVM_BOARD_VARIANT=<variant>`. Each application image carries its own SKU for update checks.

| Hardware and network | Variant | Build directory | Firmware SKU |
| --- | --- | --- | --- |
| Mini Ethernet (default) | `ethernet` | `build-ethernet` | `jetkvm-mini-ethernet` |
| Mini Wi-Fi | `wifi` | `build-wifi` | `jetkvm-mini-wireless` |
| Waveshare Ethernet | `waveshare_ethernet` | `build-waveshare-ethernet` | `waveshare-p4-nano-wifi6-db-ethernet` |
| Waveshare Wi-Fi | `waveshare_wifi` | `build-waveshare-wifi` | `waveshare-p4-nano-wifi6-db-wireless` |

The previous `waveshare_nano_wifi6_db` option selects Waveshare Ethernet and builds the current Ethernet SKU. Devices running the previous SKU require a one-time serial flash to switch to this image. Waveshare Ethernet supports the [external SPI screen](esp32-p4-nano-wifi6-db/README.md#wired-spi-screen) with SW2 on GPIO47 and SW3 on GPIO23. Waveshare Wi-Fi is headless. The pin table below describes the original Mini boards. See the [Waveshare port](esp32-p4-nano-wifi6-db/README.md) for its wiring and hardware verification status.

Waveshare Ethernet has captured 1080p30 HDMI through the TC358743 on J3 and displayed it in the browser. Waveshare Wi-Fi has also captured 1080p30 from the same adapter and displayed it in the browser. The onboard Type-C port provides power and UART. J2 and P2 expose the same target-facing USB data pair. See the [P2 wiring and VBUS isolation notes](esp32-p4-nano-wifi6-db/README.md#p2-usb-c).

## Pins

The planned custom PCB uses the same integrated TC358743, ST7789P3 display, two buttons and switchless TF socket for both builds. The Ethernet assembly leaves the C5 footprint empty. The Wi-Fi assembly adds the C5 with boot straps for ROM flashing by the P4. Both custom firmware targets still need implementation. See the [custom board pin assignments and bring-up checklist](esp32-p4-nano-wifi6-db/CUSTOM_BOARD_CHECKLIST.md).

### Original Mini boards

| Function | Ethernet board | Wi-Fi board |
| --- | --- | --- |
| Network | IP101 Ethernet | ESP32-C5-MINI over 4-bit SDIO |
| Screen MOSI / SCLK / BL | GPIO3 / GPIO13 / GPIO4 | GPIO3 / GPIO13 / GPIO4 |
| Screen DC / RST / CS | GPIO20 / GPIO21 / GPIO22 | GPIO14 / GPIO15 / GPIO16 |
| SW2 button (active low) | GPIO47 | GPIO47 |
| SW3 mode button (active low) | GPIO23 | GPIO17 |
| TF card | SDMMC slot 1 | SDMMC slot 0, GPIO39..44 |
| ESP32-C5 | — | SDMMC slot 1, GPIO18..23 |

On the Wi-Fi board the TF card and the C5 share the P4's SDMMC controller on two slots. The screen has no MISO line.

## Hotspot mode (Wi-Fi board)

Where there is no Wi-Fi network to join, the Wi-Fi board hosts its own. Hold Menu > Hotspot Mode on the display. The home screen then reads Hotspot in its header and shows the address `192.168.4.1`, the network name (`JetKVM_XXXXXX`) and the password. Join the network from a computer and open the address in a browser. The button beside QR on the display shows a QR code that joins a phone to the network; the address comes back when the phone has joined.

- The network uses WPA2 on 2.4 GHz channel 1, 6 or 11, whichever has the least traffic at the start. The firmware sets no country, and these are channels that every country permits for an access point.
- The password is made at the first boot and stays until a factory reset.
- The mode stays on over a restart. Menu > Hotspot Mode turns it off, and Menu > Set up Wi-Fi ends it.
- The device joins no network during the mode, so JetKVM Cloud, Tailscale and updates are not available.
- Settings > Network in the web UI shows the name and the password and turns the mode on and off. A start from the web UI takes the browser's own connection away, so it ends after 5 minutes unless a device joins.
- A network that is saved in the web UI during the mode is joined when the mode ends.

### ESP32-C5 connector (FPC1, Wi-Fi board)

| Pin | Net | P4 |
| --- | --- | --- |
| 1, 2 | `ESP_3V3` | 3.3 V |
| 3 | `C5_EN` | GPIO9 |
| 4 | `C5_DAT1` | GPIO21 |
| 5 | `C5_DAT0` | GPIO20 |
| 6 | `C5_CLK` | GPIO19 |
| 7 | `C5_CMD` | GPIO18 |
| 8 | `C5_DAT3` | GPIO23 |
| 9 | `C5_DAT2` | GPIO22 |
| 10, 11 | `TX0`, `RX0` | test pads only |
| 12 | `C5_BOOT` | GPIO7 |
| 13, 14 | `GND` | ground |
