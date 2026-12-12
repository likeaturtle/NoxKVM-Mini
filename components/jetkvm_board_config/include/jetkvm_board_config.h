#pragma once

/*
 * Board signals in this file are copied from the connector nets. Keep the
 * variants explicit: do not infer unlisted connector functions from a signal
 * name or from the peripheral's usual pinout.
 */

#if !defined(JETKVM_BOARD_WIFI) || !defined(JETKVM_BOARD_ETHERNET)
#error "JetKVM board variant compile definitions are missing"
#endif

#if JETKVM_BOARD_WIFI == JETKVM_BOARD_ETHERNET
#error "Exactly one JetKVM network must be selected"
#endif

#ifndef JETKVM_BOARD_WAVESHARE_NANO
#define JETKVM_BOARD_WAVESHARE_NANO 0
#endif

#define JETKVM_BOARD_HAS_LOCAL_SCREEN (!JETKVM_BOARD_WAVESHARE_NANO || JETKVM_BOARD_ETHERNET)
#define JETKVM_BOARD_HAS_HDMI_CAPTURE 1

#define TC358743_RST 32
#if JETKVM_BOARD_WAVESHARE_NANO
#define TC358743_I2C_SDA 7
#define TC358743_I2C_SCL 8
#define TC358743_INT (-1)
#define TC358743_RST_MODE GPIO_MODE_INPUT_OUTPUT_OD
#else
#define TC358743_I2C_SDA 2
#define TC358743_I2C_SCL 5
#define TC358743_INT 33
#define TC358743_RST_MODE GPIO_MODE_INPUT_OUTPUT
#endif

#define JETKVM_SCREEN_PIN_MOSI 3
#define JETKVM_SCREEN_PIN_BACKLIGHT 4
#if JETKVM_BOARD_WAVESHARE_NANO && JETKVM_BOARD_ETHERNET
#define JETKVM_SCREEN_PIN_SCLK 5
#else
#define JETKVM_SCREEN_PIN_SCLK 13
#endif

/* The Waveshare Ethernet header buttons short to ground. The original
 * boards have external 10 kOhm pull-ups. */
#if JETKVM_BOARD_WAVESHARE_NANO && JETKVM_BOARD_ETHERNET
#define JETKVM_BUTTON_PULL_UP GPIO_PULLUP_ENABLE
#else
#define JETKVM_BUTTON_PULL_UP GPIO_PULLUP_DISABLE
#endif
#define JETKVM_BUTTON_SW2_PIN 47
#if JETKVM_BOARD_WIFI
#define JETKVM_BUTTON_SW3_PIN 17
#else
#define JETKVM_BUTTON_SW3_PIN 23
#endif

/* With CONFIG_JETKVM_SCREEN_BUTTONS off, SW3 toggles the HDMI preview mode. */
#if JETKVM_BOARD_WAVESHARE_NANO
#define JETKVM_VIDEO_MODE_BUTTON_PIN (-1)
#else
#define JETKVM_VIDEO_MODE_BUTTON_PIN JETKVM_BUTTON_SW3_PIN
#endif

/* Hardware SKU sent to the release API (?sku=) and the cloud (X-Device-SKU).
 * One per board variant because the variants are separate images; the cloud
 * only serves an image built for the SKU that asks. */
#if JETKVM_BOARD_WAVESHARE_NANO && JETKVM_BOARD_WIFI
#define JETKVM_DEVICE_SKU "waveshare-p4-nano-wifi6-db-wireless"
#elif JETKVM_BOARD_WAVESHARE_NANO
#define JETKVM_DEVICE_SKU "waveshare-p4-nano-wifi6-db-ethernet"
#elif JETKVM_BOARD_WIFI
#define JETKVM_DEVICE_SKU "jetkvm-mini-wireless"
#else
#define JETKVM_DEVICE_SKU "jetkvm-mini-ethernet"
#endif

#if JETKVM_BOARD_WIFI
/* Netlist FPC2: LCD_DC, LCD_RST and LCD_CS. */
#define JETKVM_SCREEN_PIN_DC 14
#define JETKVM_SCREEN_PIN_RST 15
#define JETKVM_SCREEN_PIN_CS 16

#if !JETKVM_BOARD_WAVESHARE_NANO
/* Netlist FPC1: C5 control and four-bit SDIO host connection. */
#define JETKVM_C5_PIN_BOOT 7
#define JETKVM_C5_PIN_EN 9
#define JETKVM_C5_PIN_SDIO_CMD 18
#define JETKVM_C5_PIN_SDIO_CLK 19
#define JETKVM_C5_PIN_SDIO_D0 20
#define JETKVM_C5_PIN_SDIO_D1 21
#define JETKVM_C5_PIN_SDIO_D2 22
#define JETKVM_C5_PIN_SDIO_D3 23
#endif
#else
/* Ethernet-board screen connector nets. */
#define JETKVM_SCREEN_PIN_DC 20
#define JETKVM_SCREEN_PIN_RST 21
#define JETKVM_SCREEN_PIN_CS 22
#endif
