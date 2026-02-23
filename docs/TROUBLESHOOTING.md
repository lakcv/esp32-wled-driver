# Troubleshooting Guide

## Overview

This guide covers the most common issues with this project and their solutions.

---

## Quick Diagnosis Checklist

Before diving into specific issues, run through this checklist:

- [ ] Is the power supply outputting the correct voltage? (Use a multimeter)
- [ ] Are all grounds connected together? (Common ground)
- [ ] Is the ESP32 powered (LED on the board lit up)?
- [ ] Is WLED running? (Can you access `http://wled.local` or the IP address?)
- [ ] Is the data wire connected through the level shifter?
- [ ] Is the 470Ω resistor in line on the data path?

---

## Issue: LEDs Don't Light Up At All

### Symptoms
- Strip stays dark even after powering on
- No visible LED activity

### Causes and Solutions

**1. No 12V power to the strip**
- Verify the power supply is on and 12V is reaching the strip (+V terminal)
- Measure voltage across +12V and GND at the strip input with a multimeter
- Check polarity — red/positive to +12V, black/negative to GND

**2. No common ground**
- The most common wiring mistake
- Verify the strip GND, ESP32 GND, level shifter GND, and PSU GND are all connected
- Use a continuity tester or multimeter to verify ground connections

**3. ESP32 not running**
- Check if the ESP32 power LED is lit
- Verify 5V is reaching the ESP32 5V pin (or use USB power)
- Try restarting WLED by pressing the EN/Reset button

**4. Wrong GPIO pin configured in WLED**
- Go to Config → LED Preferences and verify the GPIO pin matches your wiring
- Default is GPIO 2

**5. No data signal reaching the strip**
- Check the level shifter is powered (both LV and HV pins connected)
- Verify the data wire path: GPIO2 → resistor → LV1 → HV1 → strip DATA

---

## Issue: "LEDs Don't Light with 12V Only" (No Data Signal)

### Explanation

> **Important:** WS2815 LEDs require **both** 12V power AND a valid data signal to illuminate. Applying 12V alone will not light them up.

Unlike simple LED strips that light up when powered, WS2815 are **smart LEDs** that need a data stream from a microcontroller. They wait for a WS281x protocol signal before displaying any color.

### Solution

1. Ensure the ESP32 is powered and running WLED
2. Verify the data wire is connected correctly through the level shifter
3. In the WLED web interface, the LEDs should turn on when you select a color or effect
4. If WLED shows the LEDs as active but they don't light, the issue is in the data wiring

---

## Issue: Only the First LED Lights Up

### Symptoms
- First LED (or first few LEDs) light up correctly
- Rest of the strip stays dark

### Causes and Solutions

**1. Level shifter not converting signal voltage**
- The first LED may pass 3.3V data but subsequent LEDs need 5V
- Verify the HV pin of the level shifter is connected to 5V
- Verify the GND is connected

**2. Data wire break after the first LED**
- Physical damage in the strip or a connection issue
- Check if the data wire has continuity past the first LED

**3. High-impedance data line**
- Verify the 470Ω resistor is on the data line between ESP32 and level shifter
- A missing resistor can cause reflections that corrupt data after the first LED

---

## Issue: LEDs Show Wrong Colors

### Symptoms
- Red appears as green, green as red, etc.
- Colors look washed out or incorrect

### Causes and Solutions

**1. Wrong color order in WLED**
- Go to **Config → LED Preferences**
- Try different color orders: GRB (default for WS2815), RGB, BGR, RBG
- WS2815 typically uses **GRB**

**2. Mismatched LED type**
- Ensure LED Type is set to **WS281x** (not APA102 or other types)

---

## Issue: LEDs Flickering

### Symptoms
- LEDs flash, flicker, or show random colors
- Flickering worsens at higher brightness

### Causes and Solutions

**1. Insufficient power supply**
- The PSU cannot supply enough current
- At high brightness, current draw spikes and voltage drops
- Use a higher-rated PSU (see [POWER_CALCULATIONS.md](POWER_CALCULATIONS.md))

**2. Missing or incorrectly placed capacitor**
- Add a **1000µF capacitor** across the +12V and GND rails at the PSU output
- The capacitor absorbs inrush current spikes

**3. Poor ground connections**
- A loose or high-resistance ground connection causes voltage fluctuations
- Re-solder or tighten all ground connections

**4. Long data wire without proper termination**
- Keep data wires as short as practical
- Ensure the 470Ω resistor is present
- For very long runs, use a data signal repeater

**5. WiFi interference on data line**
- GPIO2 on ESP32 can be affected by WiFi activity
- Try using GPIO16 or GPIO13 as the data pin instead
- Update the GPIO setting in WLED Config → LED Preferences

---

## Issue: Can't Connect to WLED WiFi / Web Interface

### Symptoms
- `http://wled.local` doesn't open
- IP address is unknown
- WLED AP not visible

### Causes and Solutions

**1. WLED AP not visible — WLED is connected to your router**
- WLED only broadcasts its own AP if it cannot connect to the configured WiFi
- Check your router's DHCP client list for a device named "wled" or similar
- Use a network scanner app (Fing, nmap) to find the IP address

**2. mDNS not working**
- `wled.local` requires mDNS/Bonjour support on your device
- Windows: Install [Bonjour for Windows](https://support.apple.com/kb/DL999)
- Use the IP address directly instead

**3. ESP32 not connecting to WiFi**
- Check WiFi credentials are correct (case-sensitive password)
- ESP32 only supports 2.4 GHz WiFi — not 5 GHz
- Reset WLED WiFi settings: Hold the ESP32 BOOT button for 5+ seconds while powered on

**4. Factory reset WLED**
- Hold BOOT button for 10+ seconds until the LED on the ESP32 starts blinking
- This resets WLED to factory defaults including WiFi settings
- Reconnect to the `WLED-AP` access point to reconfigure

---

## Issue: WLED Not Responding to App Commands

### Symptoms
- App shows the device as connected but commands don't work
- Web interface loads but changes don't take effect

### Causes and Solutions

**1. Network latency or timeout**
- Try refreshing the web interface
- Restart the WLED device (press EN/Reset)

**2. Conflicting sync settings**
- Go to **Config → Sync Interfaces** and disable UDP sync if not needed

**3. Power limit reached**
- WLED may be limiting brightness due to the max current setting
- Go to **Config → LED Preferences** and verify or increase the max current setting

---

## Issue: ESP32 Not Detected by Computer (USB)

### Symptoms
- No COM port appears when ESP32 is plugged in
- esptool or browser installer can't find the device

### Solutions

1. Try a different USB cable — many cables are charge-only (no data wires)
2. Install the correct USB driver:
   - CP2102: [SiLabs CP210x Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)
   - CH340: [WCH CH340 Driver](https://www.wch-ic.com/downloads/CH341SER_EXE.html)
3. Try a different USB port on your computer
4. Check Device Manager (Windows) or `dmesg | tail` (Linux) for error messages

---

## Getting More Help

If your issue isn't covered here:

1. **Check the WLED documentation:** [kno.wled.ge](https://kno.wled.ge)
2. **Search the WLED Discord:** [wled.me/discord](https://wled.me/discord)
3. **Open a GitHub Issue** on this repository with:
   - Description of the problem
   - What you've already tried
   - Your wiring setup
   - Photos if possible
