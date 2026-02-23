# WLED Configuration Guide

## Overview

This guide covers configuring WLED specifically for WS2815 LED strips, including effects, presets, the mobile app, and advanced features.

---

## LED Configuration for WS2815

### Accessing LED Preferences

1. Open the WLED web interface (go to `http://wled.local` or the device IP)
2. Click the **Config** (gear) icon
3. Select **LED Preferences**

### Required Settings

| Setting | Value | Explanation |
|---|---|---|
| LED Type | WS281x | WS2815 uses the WS281x single-wire protocol |
| Color Order | GRB | WS2815 LEDs expect Green-Red-Blue order |
| GPIO Pin | 2 | Default WLED data pin on ESP32 (GPIO2) |
| LED Count | (your count) | Count your LEDs or calculate: LEDs/m × strip length |
| Maximum Current (mA) | 850 | Safety limit — increase to match your PSU rating |
| Power Supply Voltage | 5 | Used for power calculations (internal to WLED) |

> **Color Order:** If your colors look wrong (red appears green, etc.), try changing the color order. Common alternatives: RGB, BGR, RBG.

### LED Count Examples

| Strip Density | Length | LED Count |
|---|---|---|
| 30 LEDs/m | 1m | 30 |
| 30 LEDs/m | 5m | 150 |
| 60 LEDs/m | 1m | 60 |
| 60 LEDs/m | 2m | 120 |
| 60 LEDs/m | 5m | 300 |
| 144 LEDs/m | 1m | 144 |

### Maximum Current Setting

WLED limits the total current drawn to protect your power supply. Calculate your maximum current:

```
Current (mA) = LED_count × 60 mA   (full white, very conservative estimate)
```

Set this to **80% of your power supply's rated current** (in mA) for safety margin.

Example: 5A PSU → 5000 mA × 0.8 = **4000 mA max current**

---

## Effects

WLED includes 100+ built-in effects. Access them by clicking the **Effects** button in the web interface or app.

### Popular Effects for WS2815

| Effect | Description | Best For |
|---|---|---|
| Solid | Single static color | Ambient lighting |
| Breathe | Color fades in and out | Relaxing/mood |
| Rainbow | Full spectrum cycling | Colorful display |
| Fire 2012 | Realistic fire simulation | Decorative |
| Theater Chase | Moving theater-style chase | Attention-grabbing |
| Bouncing Balls | Simulated bouncing balls | Dynamic display |
| Twinkle | Random sparkle effect | Stars/holiday |
| Sunrise | Gradual warm sunrise | Wake-up alarm |
| Colorloop | Slow hue cycling | Subtle ambiance |

### Effect Controls

For each effect you can adjust:
- **Speed**: How fast the animation runs
- **Intensity**: Varies by effect (density, brightness variation, etc.)
- **Colors**: Primary (FX), Secondary (BG), and third color palette

---

## Color Palettes

Palettes define the colors used by effects that support them. Access via the **Palettes** tab.

| Palette | Colors |
|---|---|
| Default | Red, Yellow, Blue |
| Rainbow | Full spectrum |
| Sunset | Orange, Red, Pink |
| Ocean | Blues and greens |
| Forest | Greens and browns |
| Party | Bright multicolor |

---

## Presets

Presets save your current configuration (effect, color, brightness, speed) for quick recall.

### Creating a Preset

1. Set up the effect, color, and brightness you want to save
2. Click the **Presets** icon (bookmark icon)
3. Click the **+** button to save
4. Give it a name and optionally assign a quick-load slot
5. Click **Save**

### Preset Examples to Create

| Name | Effect | Color | Brightness |
|---|---|---|---|
| Night mode | Solid | Warm white | 10% |
| Party | Rainbow | Multi | 100% |
| Focus | Solid | Cool white | 80% |
| Movie time | Solid | Deep red | 5% |
| Sunrise | Sunrise | Warm → white | 80% |

### Boot Preset

Set a default preset that loads when WLED starts:
1. Go to **Config → LED Preferences**
2. Set **Boot Preset** to your desired preset number
3. Click **Save**

---

## Mobile App Usage

### Download

- **iOS:** [WLED on App Store](https://apps.apple.com/us/app/wled/id1551991238)
- **Android:** [WLED on Google Play](https://play.google.com/store/apps/details?id=ca.cgagnier.wlednativeandroid)

### Adding Your Device

1. Open the WLED app
2. Tap the **+** button to add a device
3. Enter the device IP address or hostname (`wled.local`)
4. The device appears in your device list

### App Features

- **Color wheel:** Pick any color with a touch
- **Brightness slider:** Adjust overall brightness
- **Effects tab:** Browse and preview all 100+ effects
- **Presets tab:** Save and load your favorite configurations
- **Segments:** Control different sections of your strip independently
- **Sync:** Synchronize multiple WLED devices together

---

## BLE vs WiFi

WLED supports both WiFi and Bluetooth Low Energy (BLE) control.

| Feature | WiFi | BLE |
|---|---|---|
| Range | ~30m indoors, whole home via network | ~10m direct |
| Requires router | Yes | No |
| Mobile app needed | No (web browser works) | Yes |
| Multiple controllers | Easy (same network) | Per-device |
| Latency | Low (~50ms) | Very low (<10ms) |
| Setup complexity | Easy | Easy |
| Recommended for | Home installations | Portable/outdoor |

**Enable BLE in WLED:**
1. Go to **Config → WiFi Setup**
2. Enable **Bluetooth (BLE)**
3. Click Save and reboot

---

## WiFi Configuration

### Static IP Address

For reliable access, assign a static IP to your WLED device:

**Option A: In WLED (manual static IP)**
1. Go to **Config → WiFi Setup**
2. Enter your desired IP address, subnet mask, and gateway
3. Click **Save**

**Option B: In your router (DHCP reservation — recommended)**
1. Log into your router
2. Find the DHCP reservation / static lease section
3. Add an entry for your WLED device's MAC address
4. Assign it a fixed IP (e.g., `192.168.1.100`)

### mDNS Hostname

By default WLED is accessible at `http://wled.local`. Change the hostname:
1. Go to **Config → WiFi Setup**
2. Change the **mDNS name** (e.g., `bedroom-leds`)
3. Access it at `http://bedroom-leds.local`

---

## Advanced Features

### Segments

Segments let you control different sections of the same LED strip independently:

1. Go to **Config → LED Preferences**
2. Click **+ Add Segment**
3. Set start/end LED indices for each segment
4. Assign different effects and colors per segment

### Sync / WLED Instances

Synchronize multiple WLED devices to act together:
1. Go to **Config → Sync Interfaces**
2. Enable **UDP Realtime** or **E1.31/ArtNet**
3. All devices on the same network will sync automatically if configured

### Home Automation Integration

WLED integrates with:

| Platform | Integration Method |
|---|---|
| Home Assistant | Auto-discovered via mDNS or WLED integration |
| Google Home | Via third-party smart home bridge |
| Amazon Alexa | Via WLED Alexa integration or Emulated Hue |
| MQTT | Enable in Config → Sync Interfaces |
| REST API | Built-in JSON API at `http://wled.local/json` |

### Music Reactive

WLED supports music-reactive effects with an **analog microphone** or **line-in input**:
1. Connect a microphone to an ESP32 ADC pin
2. Go to **Config → LED Preferences**
3. Enable the audio reactive plugin
4. Select the correct ADC pin

> Music reactive requires WLED AudioReactive build (`WLED_0.14.x_ESP32_audioreactive.bin`).
