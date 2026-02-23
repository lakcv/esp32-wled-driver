# WLED Installation Guide

## Overview

This guide walks you through flashing the WLED firmware onto your ESP32 DevKit V1 and completing the initial WiFi setup.

> **Estimated time:** 10–20 minutes

---

## Method 1: Web Installer (Recommended)

The easiest method — no software installation required. Works directly in your browser.

### Requirements

- Google Chrome or Microsoft Edge browser (other browsers do not support Web Serial API)
- USB cable to connect ESP32 to your computer
- Internet connection

### Steps

#### 1. Open the WLED Web Installer

Navigate to **[install.wled.me](https://install.wled.me)** in Chrome or Edge.

#### 2. Connect the ESP32

Plug your ESP32 DevKit V1 into your computer using a USB cable.

> If your ESP32 is not detected, you may need to install the USB driver:
> - **CP2102 chip:** [Download CP210x driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)
> - **CH340 chip:** [Download CH340 driver](https://www.wch-ic.com/downloads/CH341SER_EXE.html)

#### 3. Install WLED

1. Click **"Install WLED"** on the installer page
2. A browser dialog will appear asking you to select a serial port — select your ESP32 (typically `COM3` on Windows or `/dev/ttyUSB0` on Linux/macOS)
3. Click **Connect**
4. Click **Install WLED**
5. Wait for the flashing process to complete (~1–2 minutes)

> ⚠️ Do not unplug the ESP32 during flashing.

#### 4. WiFi Setup Wizard

After flashing completes, the installer will offer to configure WiFi:

1. Click **"Next"** to proceed to WiFi setup
2. Enter your home WiFi **network name (SSID)** and **password**
3. Click **"Connect"**
4. The ESP32 will reboot and connect to your WiFi

#### 5. Access WLED

After connecting to WiFi:
- The installer will show the IP address of your WLED device (e.g., `192.168.1.42`)
- Open that IP address in any browser on the same network
- You can also access it at **`http://wled.local`** from devices that support mDNS (macOS, iOS, most Linux)

> **Bookmark the IP address** or set a static IP/hostname in your router for easier access.

---

## Method 2: Manual Flashing with esptool

Use this method if the web installer doesn't work or you prefer command-line tools.

### Requirements

- Python 3 installed
- esptool.py (`pip install esptool`)
- WLED firmware binary (download from [WLED Releases](https://github.com/Aircoookie/WLED/releases))

### Steps

#### 1. Download WLED Firmware

From the [WLED releases page](https://github.com/Aircoookie/WLED/releases), download the latest `.bin` file for ESP32:
- File name example: `WLED_0.14.4_ESP32.bin`

#### 2. Find the Serial Port

**Windows:** Open Device Manager → Ports (COM & LPT) → note the COM port (e.g., `COM4`)

**macOS/Linux:**
```bash
ls /dev/tty*
# Look for: /dev/ttyUSB0 or /dev/ttyACM0
```

#### 3. Flash the Firmware

```bash
# Erase existing flash first (recommended for clean install)
esptool.py --port /dev/ttyUSB0 --baud 115200 erase_flash

# Flash the WLED firmware
esptool.py --port /dev/ttyUSB0 --baud 115200 write_flash -z 0x0 WLED_0.14.4_ESP32.bin
```

Replace `/dev/ttyUSB0` with your actual serial port and the filename with your downloaded binary.

> If you get a "Failed to connect" error, hold the **BOOT** button on the ESP32 while running the flash command, then release it once flashing starts.

#### 4. First Boot and WiFi Setup

After flashing:
1. Unplug and re-plug the USB cable (or press the EN/Reset button)
2. On your phone or computer, look for a WiFi network called **`WLED-AP`**
3. Connect to `WLED-AP` (password: `wled1234`)
4. A captive portal will open — enter your home WiFi credentials
5. The ESP32 will reboot and join your network

---

## First-Time Setup Checklist

After the ESP32 is on your network, complete this checklist in the WLED web interface:

### Access the Web Interface

Open your browser and go to `http://wled.local` or the device's IP address.

### Configure LED Settings

Go to **Config → LED Preferences**:

| Setting | Recommended Value | Notes |
|---|---|---|
| LED Type | WS281x | WS2815 uses the WS281x protocol |
| Color Order | GRB | Standard for WS2815 |
| GPIO Pin | 2 | ESP32 GPIO2 (or your chosen pin) |
| LED Count | (count your LEDs) | 30/m × strip length in meters |
| Maximum Current | 850 mA | Safety limit, increase carefully |
| Power Supply Voltage | 5V | WLED power calculations use 5V base |

Click **Save** to apply.

### Configure WiFi (Optional)

Go to **Config → WiFi Setup** to:
- Change the WLED access point name/password
- Set a static IP address
- Configure the mDNS hostname (default: `wled`)

### Security (Recommended)

Go to **Config → Security & Updates**:
- Set an **OTA password** to prevent unauthorized firmware updates over the network
- Optionally enable the web interface password

---

## Verifying the Installation

1. On the WLED main page, the LED strip should show white or a rainbow effect
2. Click **Effects** and select a different effect — the LEDs should change
3. Change the color using the color wheel
4. Check **Info** page for WLED version, IP address, and uptime

---

## Over-the-Air (OTA) Updates

Once WLED is installed, you can update it wirelessly:

1. Go to **Config → Security & Updates**
2. Click **Manual OTA Update**
3. Upload the new `.bin` firmware file
4. The ESP32 will flash and reboot automatically

---

## WLED Version Information

This guide was tested with:

| Software | Version |
|---|---|
| WLED | 0.14.x |
| ESP32 Arduino Core | 2.x |

Check [github.com/Aircoookie/WLED/releases](https://github.com/Aircoookie/WLED/releases) for the latest version.
