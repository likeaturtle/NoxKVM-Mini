# ESP32-C5 ESP-Hosted-MCU firmware

These are zlib-compressed flash images of the [ESP-Hosted-MCU](https://github.com/espressif/esp-hosted-mcu) 2.12.3 slave firmware for the Wi-Fi board's ESP32-C5 coprocessor, built with ESP-IDF 5.5.4. The version must match the P4 host component `espressif/esp_hosted` 2.12.3, and the 4-bit SDIO settings in `sdkconfig.wifi.defaults` must match the build.

The original Mini W build (`wifi`) embeds these images. At boot, `jetkvm_c5_wifi.c` connects to the C5 ROM over SDIO and rewrites any image whose MD5 differs. It leaves the OTA data image alone unless another image changed, because the C5 bootloader updates it.

The stock Waveshare Wi-Fi build expects a working ESP-Hosted slave. Its P4 controls C5 EN, while C5 BOOT goes to the header and IO27 is pulled high. The tested onboard slave runs 2.12.9 with streaming SDIO reception. Updating a running slave over ESP-Hosted would require compatible OTA support and partitions on the C5 and an updater on the P4. That updater is still unimplemented. For a custom board that must start with blank C5 flash, see the [ROM boot wiring and firmware pairing](../../../docs/esp32-p4-nano-wifi6-db/CUSTOM_BOARD_CHECKLIST.md).

Regenerate the files from a slave build with `tools/package_c5_hosted_firmware.sh /path/to/esp-hosted-mcu-build`. P4 builds need no C5 toolchain.
