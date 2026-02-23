# Hardware Guide

## Overview

This guide covers the hardware components used in this project, their specifications, and sourcing recommendations.

---

## ESP32 DevKit V1

### Description

The **ESP32 DevKit V1** is a development board built around Espressif's ESP32-WROOM-32 module. It provides:
- Dual-core 240 MHz Xtensa LX6 processor
- 4 MB Flash memory
- 520 KB SRAM
- Integrated 2.4 GHz WiFi (802.11 b/g/n)
- Integrated Bluetooth 4.2 (Classic + BLE)
- 3.3V operating voltage GPIO pins
- USB-to-Serial (CP2102 or CH340 chip, depending on vendor)

### ESP32 DevKit V1 Pinout

```
                  ┌──────────────────────────────┐
    3.3V power ── │ 3V3       [USB]          GND │ ── Ground
                  │ EN                        23  │
                  │ VP (GPIO36, input only)   22  │
                  │ VN (GPIO39, input only)   TX0 │ ── UART TX
                  │ GPIO34 (input only)       RX0 │ ── UART RX
                  │ GPIO35 (input only)        21 │
                  │ GPIO32                     19 │
                  │ GPIO33                     18 │
                  │ GPIO25                      5 │
                  │ GPIO26                     17 │
                  │ GPIO27                     16 │
                  │ GPIO14                      4 │
                  │ GPIO12                      0 │ ← Boot button
                  │ GND                         2 │ ← LED data (default)
                  │ GPIO13                     15 │
                  │ SD2 (GPIO9)               SD1 │
                  │ SD3 (GPIO10)              SD0 │
                  │ CMD (GPIO11)              CLK │
                  │ 5V power                  GND │ ── Ground
                  └──────────────────────────────┘
```

### Key Pins for This Project

| Pin | Label | Function |
|---|---|---|
| GPIO2 | 2 | LED data output (default for WLED) |
| 5V | 5V | 5V power input from buck converter |
| GND | GND | Ground (connect to common ground) |
| EN | EN | Enable / Reset pin |
| GPIO0 | 0 | Boot mode — hold LOW during flash if needed |

### USB Chip Variants

| Variant | USB Chip | Driver |
|---|---|---|
| Most common | CP2102 | [CP210x Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) |
| Budget boards | CH340 | [CH340 Driver](https://www.wch-ic.com/downloads/CH341SER_EXE.html) |

> Check Device Manager (Windows) or `ls /dev/tty*` (macOS/Linux) to identify which chip you have.

---

## WS2815 LED Strip

### Description

The **WS2815** is a 12V addressable RGB LED strip. Each LED contains an integrated WS281x-compatible control IC.

### Key Specifications

| Specification | Value |
|---|---|
| Supply Voltage | 12V DC |
| Communication | Single-wire, 800 kHz PWM |
| Protocol | WS281x compatible |
| Color Order | GRB (Green-Red-Blue) |
| LEDs per meter | 30, 60, or 144 (choose your density) |
| Power per LED | ~45 mW per LED at full white |
| Power per meter (60 LED/m) | ~2.7W/m at full brightness |
| Current per meter (60 LED/m) | ~0.225A/m at full brightness |
| Maximum data rate | 800 kHz |
| Data signal voltage | 3.5V – 5V (requires level shifter from ESP32's 3.3V) |
| Backup data line | Yes — WS2815 has a backup data wire (connect to data or GND) |

### WS2815 vs WS2812B

| Feature | WS2815 | WS2812B |
|---|---|---|
| Voltage | 12V | 5V |
| Backup data line | Yes | No |
| Power efficiency | Better over long runs | Good for short runs |
| Brightness | Higher | Standard |
| Level shifter needed | Yes (3.3V → 5V data) | Yes (3.3V → 5V data) |

### WS2815 Wire Colors

| Wire Color | Function |
|---|---|
| Red | +12V Power |
| White (or Black) | Ground |
| Green | Data Input |
| Blue | Backup Data Input (connect to Data or GND) |

> **Note:** Wire colors vary by manufacturer. Always verify with a multimeter before connecting power.

---

## 4-Channel Logic Level Shifter

### Description

The ESP32 outputs 3.3V logic signals, but WS2815 LEDs require 3.5V–5V on the data line. A **bidirectional level shifter** converts the ESP32's 3.3V output to 5V for reliable LED control.

### Recommended Module

- **SparkFun Logic Level Converter** (BSS138-based)
- **Generic 4-channel I2C/SPI level shifter** (widely available, $1–3)

### Pinout

| Pin | Description |
|---|---|
| LV | Low-voltage side power (connect to ESP32 3.3V) |
| HV | High-voltage side power (connect to 5V) |
| GND | Ground (common ground) |
| LV1–LV4 | Low-voltage signal channels (connect to ESP32 GPIO) |
| HV1–HV4 | High-voltage signal channels (connect to LED strip data) |

---

## Buck Converter (12V to 5V)

### Description

A **step-down (buck) converter** reduces the 12V power supply voltage to 5V for powering the ESP32. This avoids needing a separate 5V power supply.

### Specifications Required

| Parameter | Minimum Value |
|---|---|
| Input Voltage | 12V (up to 35V input typical) |
| Output Voltage | 5V (adjustable or fixed) |
| Output Current | 1A minimum (2A recommended) |
| Efficiency | ≥ 80% |

### Popular Modules

- **LM2596 step-down module** — cheap, adjustable, widely available
- **MP1584EN module** — compact, efficient
- **XL4016 module** — higher current capability

> If using an adjustable module, set the output to **exactly 5.0V** before connecting the ESP32.

---

## Power Supply

### Requirements

| Parameter | Value |
|---|---|
| Output Voltage | 12V DC |
| Output Current | ≥ 2A per meter of WS2815 LEDs (with headroom) |
| Connector | DC barrel jack or terminal block |
| Safety | CE/UL certified recommended |

> See [POWER_CALCULATIONS.md](POWER_CALCULATIONS.md) for calculating exact power requirements.

---

## Sourcing Recommendations

All components are widely available. Search terms for finding them:

| Component | Search Terms |
|---|---|
| ESP32 DevKit V1 | "ESP32 DevKit V1", "ESP-WROOM-32 development board" |
| WS2815 LED strip | "WS2815 LED strip 12V 60LED/m" |
| Level shifter | "4-channel logic level shifter BSS138" |
| Buck converter | "LM2596 12V to 5V step down module" |
| 12V power supply | "12V 5A LED power supply switching" |
| 1000µF capacitor | "1000uF 16V electrolytic capacitor" |
| 470Ω resistor | "470 ohm resistor 1/4W" |

**Online stores:** Amazon, AliExpress, eBay, Adafruit, SparkFun, Mouser, DigiKey
