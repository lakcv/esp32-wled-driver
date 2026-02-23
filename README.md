# ESP32 WLED Driver — WS2815 LED Strip Controller

![WLED](https://img.shields.io/badge/WLED-0.14.x-blue)
![ESP32](https://img.shields.io/badge/ESP32-DevKit%20V1-green)
![License](https://img.shields.io/badge/License-MIT-yellow)
![Status](https://img.shields.io/badge/Status-Production%20Ready-brightgreen)

> Control a **WS2815 12V addressable RGB LED strip** wirelessly using an **ESP32 DevKit V1** and the open-source **WLED firmware**. Includes 100+ animated effects, a mobile app, web interface, and optional voice control — no custom code required.

---

## ✨ Features

- 🌈 **100+ built-in LED effects** (solid colors, animations, patterns)
- 📱 **Mobile app control** — free WLED app for iOS and Android
- 🌐 **Web interface** — control from any browser on your network
- 📡 **WiFi & BLE** — choose your connectivity method
- 🎙️ **Voice control** compatible with Amazon Alexa and Google Home
- 🎵 **Music reactive** effects with optional microphone add-on
- 💾 **Preset system** — save and recall favorite effects
- ⏰ **Scheduling** — timers and sunrise/sunset automation
- 🔌 **Easy setup** — flash via browser, no IDE needed

---

## ⚡ Quick Start (5 Steps)

> **Estimated time:** 30–60 minutes for first-time builders

1. **Assemble hardware** — Connect the ESP32, level shifter, and WS2815 strip per the [Wiring Guide](docs/WIRING_GUIDE.md). Ensure all grounds are common.
2. **Power on** — Apply 12V to the LED strip power rails and 5V to the ESP32.
3. **Flash WLED** — Open [install.wled.me](https://install.wled.me) in Chrome/Edge, connect ESP32 via USB, and click **Install**.
4. **Configure WiFi** — Connect to the `WLED-AP` access point that appears, enter your home WiFi credentials.
5. **Configure LEDs** — In the WLED web UI, go to **Config → LED Preferences**, set GPIO pin to `2`, enter your LED count, set color order to `GRB`, and save.

🎉 Your LEDs should now light up and be controllable from the WLED app!

---

## 🛒 Hardware Requirements

| Component | Specification | Qty | Est. Cost |
|---|---|---|---|
| ESP32 DevKit V1 | ESP-WROOM-32, CP2102 or CH340 USB | 1 | $5–10 |
| WS2815 LED Strip | 12V, 60 LEDs/m, IP30 or IP65 | 1–5m | $10–40 |
| 12V Power Supply | Rated ≥ 2A per meter of LEDs | 1 | $10–20 |
| 4-CH Level Shifter | 3.3V ↔ 5V, BSS138 or similar | 1 | $1–3 |
| Buck Converter | 12V → 5V, ≥ 1A (for ESP32) | 1 | $2–5 |
| 470Ω Resistor | 1/4W, for data line protection | 1 | <$1 |
| 1000µF Capacitor | 16V+, across power supply | 1 | <$1 |
| Jumper Wires | Male-to-male and male-to-female | 20+ | $2–5 |
| Breadboard or PCB | For prototyping or permanent build | 1 | $2–5 |

> 📋 Full details with purchase links: [BOM.md](hardware/BOM.md)

---

## 🔌 Wiring Overview

```
12V PSU ──────────────────── WS2815 +12V rail
12V PSU → Buck Converter → ESP32 5V & GND
WS2815 GND ─── Level Shifter GND ─── ESP32 GND  (common ground!)
ESP32 GPIO2 → 470Ω → Level Shifter LV1 → Level Shifter HV1 → WS2815 Data
```

> ⚠️ **Critical:** All components must share a **common ground**.

📖 Full wiring instructions with diagrams: [WIRING_GUIDE.md](docs/WIRING_GUIDE.md)

---

## 💻 Software Setup

### Flash WLED Firmware

The easiest method uses the browser-based WLED installer — no software installation needed:

1. Open **Google Chrome** or **Microsoft Edge** (other browsers may not support Web Serial)
2. Visit [install.wled.me](https://install.wled.me)
3. Connect your ESP32 to your computer via USB
4. Select your ESP32 board and click **Install**
5. Follow the on-screen wizard

> For detailed instructions including manual flashing: [WLED_INSTALLATION.md](docs/WLED_INSTALLATION.md)

### Configure WLED for WS2815

After flashing, configure these critical settings in the WLED web interface:

| Setting | Value | Location |
|---|---|---|
| LED Type | WS281x | Config → LED Preferences |
| Data GPIO | 2 | Config → LED Preferences |
| LED Count | (your strip length) | Config → LED Preferences |
| Color Order | GRB | Config → LED Preferences |
| Max Current | 850 mA | Config → LED Preferences |

> Detailed configuration guide: [WLED_CONFIGURATION.md](docs/WLED_CONFIGURATION.md)

---

## 📱 Mobile App

Download the free **WLED** app to control your LEDs from your phone:

- **iOS (iPhone/iPad):** [WLED on the App Store](https://apps.apple.com/us/app/wled/id1551991238)
- **Android:** [WLED on Google Play](https://play.google.com/store/apps/details?id=ca.cgagnier.wlednativeandroid)

The app lets you:
- Select and customize 100+ effects
- Pick colors with a color wheel
- Save and manage presets
- Set timers and schedules
- Sync multiple LED controllers

---

## 📸 Project Photos

| Assembled Hardware | Wiring Closeup |
|---|---|
| *(add photo)* | *(add photo)* |

| Mobile App | LEDs in Action |
|---|---|
| *(add screenshot)* | *(add photo)* |

> 💡 Submit your build photos by opening a Pull Request or GitHub Issue!

---

## 📚 Documentation

| Document | Description |
|---|---|
| [HARDWARE_GUIDE.md](docs/HARDWARE_GUIDE.md) | ESP32 pinout, WS2815 specs, component details |
| [WIRING_GUIDE.md](docs/WIRING_GUIDE.md) | Step-by-step wiring with ASCII diagrams |
| [WLED_INSTALLATION.md](docs/WLED_INSTALLATION.md) | Flash firmware and first-time setup |
| [WLED_CONFIGURATION.md](docs/WLED_CONFIGURATION.md) | Configure WLED for WS2815, effects, presets |
| [POWER_CALCULATIONS.md](docs/POWER_CALCULATIONS.md) | Calculate power requirements and select PSU |
| [TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) | Common problems and solutions |
| [BOM.md](hardware/BOM.md) | Bill of materials with costs and links |
| [Examples README](examples/README.md) | Custom Arduino code examples |

---

## 🔧 Troubleshooting Quick Tips

| Symptom | Quick Fix |
|---|---|
| LEDs don't light up | Check 12V power and common ground |
| Only first LED lights | Verify level shifter wiring and 470Ω resistor |
| Wrong colors | Change color order from GRB to RGB or BGR in WLED |
| Can't connect to WiFi | Hold ESP32 BOOT button 5 sec to reset WLED WiFi settings |
| Flickering LEDs | Add 1000µF capacitor across power supply, check ground connections |

> Full troubleshooting guide: [TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md)

---

## ❓ FAQ

**Why WLED instead of custom Arduino code?**
WLED gives you 100+ effects, a mobile app, web interface, scheduling, and integrations out of the box — all without writing a single line of code. It's actively maintained and has a large community. Custom code is still an option (see [examples/](examples/)).

**Can I use custom Arduino/PlatformIO code instead?**
Yes! The [examples/](examples/) folder contains FastLED sketches for basic testing, BLE control, and serial control. These are great for learning or building custom behaviors on top of the hardware.

**What about Raspberry Pi?**
The Raspberry Pi runs Linux and is better suited for more complex applications. For LED strip control, the ESP32 is simpler, cheaper, uses less power, and WLED runs natively on it. You can integrate WLED with a Raspberry Pi-based home automation system (e.g., Home Assistant) if needed.

**BLE vs WiFi — which should I use?**
- **WiFi**: Better range, works across your home network, supports web interface and app without being on the same device. Recommended for most users.
- **BLE**: Lower latency, works without a router, useful in areas without WiFi. Limited range (~10m). Good for portable projects.

**What LED strips are compatible?**
Any WS281x-based strip works: WS2811, WS2812B, WS2813, WS2815, SK6812, and more. Each may have a different voltage requirement and color order. WS2815 uses 12V and GRB color order.

---

## 🤝 Contributing

Contributions are welcome! To contribute:

1. Fork this repository
2. Create a feature branch (`git checkout -b feature/my-improvement`)
3. Make your changes and test them
4. Commit with a clear message (`git commit -m 'Add: improved wiring diagram'`)
5. Push to your fork and open a Pull Request

Please keep changes consistent with the beginner-friendly style of this documentation.

---

## 📄 License

This project is licensed under the **MIT License** — see [LICENSE](LICENSE) for details.

WLED firmware is licensed separately under the [WLED License](https://github.com/Aircoookie/WLED/blob/main/LICENSE).

---

## 🙏 Acknowledgments

- [WLED Project](https://github.com/Aircoookie/WLED) by Aircoookie — the incredible open-source firmware that makes this project possible
- [ESP32 Community](https://esp32.com/) — forums and documentation
- [FastLED Library](https://github.com/FastLED/FastLED) — used in the example sketches
- [WLED Documentation](https://kno.wled.ge/) — official WLED knowledge base

