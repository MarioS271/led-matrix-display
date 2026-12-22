# LED Matrix Screen

A 14x14 RGB LED matrix on a custom PCB, driven by an ESP32-S3. The board has an IMU, a buzzer,
a user button and USB-C for power and flashing. The repository contains both the hardware design (KiCad)
and the firmware (C++ on ESP-IDF).

---

## 1. Hardware

| Component       | Part                                                          |
|-----------------|---------------------------------------------------------------|
| Microcontroller | ESP32-S3-WROOM-1 N8R8 (8 MB flash, 8 MB PSRAM)                |
| Display         | 196x XL-1615RGBC-RF RGB LEDs (14x14)                          |
| Column drivers  | 2x TLC5947 (24-channel, 12-bit PWM constant current sink)     |
| Row drivers     | CD74HCT154 4-to-16 decoder switching 14x AO3401A P-MOSFETs    |
| IMU             | ICM-42688-P                                                   |
| Audio           | FUET-1030-3V passive piezo buzzer                             |
| Power           | USB-C or external 5 V pin header, XC6210 3.3 V regulator      |

The KiCad project is located in [hardware](hardware). [hardware/production](hardware/production) contains the
fabrication files (Gerbers, BOM, placement positions), and [hardware/bom/ibom.html](hardware/bom/ibom.html)
is an interactive BOM for assembly. Datasheets are collected in [datasheets](datasheets).

---

## 2. Software

> **Disclaimer:** The Software does not work yet.

The firmware is written in C++ (GNU++23) using the ESP-IDF framework and is built with PlatformIO.
It lives in [software](software):

| Path                       | Content                                              |
|----------------------------|------------------------------------------------------|
| [src](software/src)        | Firmware entrypoint and implementations              |
| [include](software/include)| Headers, constants and configuration flags           |
| [src/hal](software/src/hal)| Hardware abstraction layer for the ESP32 peripherals |
| [lib](software/lib)        | Logger and error handling                            |

### 2.1. Requirements

- [PlatformIO](https://platformio.org/), either as CLI or IDE extension. It downloads the toolchain and ESP-IDF automatically.
- A USB-C data cable

### 2.2. Building and Flashing

Connect the board via USB-C and run:

```sh
cd software
pio run                   # build
pio run --target upload   # build and flash
pio device monitor        # open the serial console
```

The serial console runs over the ESP32-S3's native USB port, so no USB-to-UART adapter is needed.

### 2.3. Configuration

The firmware is configured at compile time in [software/include/flags.h](software/include/flags.h):

| Flag                          | Description                                  |
|-------------------------------|----------------------------------------------|
| `ENABLE_COLOR_LOGGING`        | Colored log output on the serial console     |
| `LOWEST_LOG_LEVEL`            | Most verbose log level which is output       |
| `ENABLED_VERBOSE_LOG_SOURCES` | Modules which are allowed to log verbosely   |
| `ENABLE_IMU`                  | Enables the IMU                              |
| `ENABLE_BUZZER`               | Enables the buzzer                           |

ESP-IDF settings are located in [software/sdkconfig.defaults](software/sdkconfig.defaults).

---

## 3. License

This project is licensed under the **GNU General Public License v3.0** (GPL-3.0-only). See [LICENSE](LICENSE) for details.
