# Examples — Custom Arduino Code

## Overview

This folder contains custom Arduino/C++ sketches for the ESP32 + WS2815 LED strip. These examples are for users who want to write their own firmware instead of (or in addition to) using WLED.

---

## When to Use WLED vs Custom Code

| Scenario | Recommendation |
|---|---|
| You want 100+ effects out of the box | **Use WLED** |
| You want a mobile app and web interface | **Use WLED** |
| You want WiFi/BLE control without coding | **Use WLED** |
| You need a specific effect not in WLED | **Custom code** |
| You're integrating LEDs into a larger project | **Custom code** |
| You want to learn ESP32 programming | **Custom code** |
| You need a custom communication protocol | **Custom code** |
| You want to understand how it all works | **Both — start with examples then explore WLED source** |

---

## Examples

### 1. `basic-test/basic-test.ino`

**Purpose:** Verify your hardware is correctly wired before flashing WLED.

**What it does:**
- Cycles through solid red, green, blue, and white
- Runs a rainbow wipe animation
- Outputs status to Serial Monitor

**Libraries needed:**
- FastLED

**Use this when:** You've assembled the hardware and want to confirm everything works before setting up WLED.

---

### 2. `ble-control/ble-control.ino`

**Purpose:** Control LED color and brightness via Bluetooth Low Energy (BLE).

**What it does:**
- Advertises a BLE service named `WS2815-Control`
- Accepts RGB color writes (3 bytes: R, G, B)
- Accepts brightness writes (1 byte: 0–255)
- Compatible with any BLE scanner app (e.g., nRF Connect, LightBlue)

**Libraries needed:**
- FastLED
- ArduinoBLE

**Use this when:** You want simple BLE control without the full WLED stack, or you're building a custom mobile app.

---

### 3. `serial-control/serial-control.ino`

**Purpose:** Control LEDs from a computer via the serial port (USB).

**What it does:**
- Accepts text commands over Serial Monitor (115200 baud)
- Commands: `color R G B`, `brightness N`, `effect rainbow`, `effect fire`, `effect off`, `status`, `help`
- Great for testing and learning

**Libraries needed:**
- FastLED

**Use this when:** You want to test effects from your computer, prototype a new effect, or learn how to drive WS2815 LEDs with code.

---

## Installation

### Arduino IDE Setup

1. Install [Arduino IDE](https://www.arduino.cc/en/software) (version 2.x recommended)
2. Add ESP32 board support:
   - Go to **File → Preferences**
   - Add this URL to "Additional boards manager URLs":
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Open **Tools → Board → Boards Manager**
   - Search for "esp32" and install the Espressif package
3. Install libraries via **Sketch → Include Library → Manage Libraries**:
   - Search for and install **FastLED** (by Daniel Garcia)
   - Search for and install **ArduinoBLE** (by Arduino, needed for BLE example only)

### Board Selection

In Arduino IDE, select:
- **Board:** `ESP32 Dev Module` or `DOIT ESP32 DEVKIT V1`
- **Port:** Your ESP32's COM port (see Device Manager on Windows, `/dev/ttyUSB0` on Linux)
- **Upload Speed:** 115200

### Uploading

1. Open the `.ino` file for the example you want
2. Set `NUM_LEDS` to match your strip length
3. Click **Upload** (right arrow button)
4. If upload fails, hold the **BOOT** button on the ESP32 while clicking Upload, release after the upload starts

---

## Modifying the Examples

### Change the Number of LEDs

Edit the `#define NUM_LEDS` line at the top of each sketch:

```cpp
#define NUM_LEDS    60   // Change this to match your strip
```

### Change the Data Pin

Edit the `#define DATA_PIN` line:

```cpp
#define DATA_PIN    2    // Change to your GPIO pin number
```

### Change Brightness

Edit the `#define BRIGHTNESS` line (0 = off, 255 = max):

```cpp
#define BRIGHTNESS  50   // Start low to avoid overloading PSU
```

### Change Color Order

If colors appear wrong, edit `COLOR_ORDER`:

```cpp
#define COLOR_ORDER GRB  // Try: GRB, RGB, BGR, RBG
```

---

## Next Steps

Once you're comfortable with these examples, explore:

- **WLED source code:** [github.com/Aircoookie/WLED](https://github.com/Aircoookie/WLED) — see how professional LED firmware is structured
- **FastLED documentation:** [fastled.io](http://fastled.io) — comprehensive library reference
- **ESP32 Arduino reference:** [docs.espressif.com](https://docs.espressif.com) — full hardware documentation
- **WLED JSON API:** Control WLED programmatically from your own code
