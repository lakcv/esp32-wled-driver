# Bill of Materials (BOM)

## Project: ESP32 WS2815 WLED Controller

> All prices are approximate USD. Prices vary by supplier and region.

---

## Core Components

| # | Component | Specification | Qty | Est. Unit Cost | Est. Total | Search Term / Notes |
|---|---|---|---|---|---|---|
| 1 | ESP32 DevKit V1 | ESP-WROOM-32, 38-pin, CP2102 or CH340 | 1 | $5–10 | $5–10 | "ESP32 DevKit V1 38pin" |
| 2 | WS2815 LED Strip | 12V, 60 LEDs/m, 5m reel, IP30 | 1–5m | $8–15/m | $10–40 | "WS2815 12V 60LED strip" |
| 3 | 12V Power Supply | Switching, 5A minimum, DC barrel output | 1 | $10–20 | $10–20 | "12V 5A switching power supply" |
| 4 | Level Shifter | 4-channel, 3.3V↔5V, BSS138 | 1 | $1–3 | $1–3 | "4 channel logic level shifter BSS138" |
| 5 | Buck Converter | 12V→5V, LM2596 or similar, 2A+ | 1 | $2–5 | $2–5 | "LM2596 step down 12V to 5V" |
| 6 | 470Ω Resistor | 1/4W, ±5% tolerance | 2–5 | <$0.10 | <$1 | "470 ohm resistor pack" |
| 7 | 1000µF Capacitor | Electrolytic, 16V or higher | 2 | <$0.50 | <$1 | "1000uF 16V capacitor" |

---

## Wiring & Connectors

| # | Component | Specification | Qty | Est. Unit Cost | Est. Total | Notes |
|---|---|---|---|---|---|---|
| 8 | Jumper Wires | Male-to-male, 20cm | 20 | $0.05 | $2–5 | 20-piece pack |
| 9 | Jumper Wires | Male-to-female, 20cm | 10 | $0.05 | $1–2 | For ESP32 to breadboard |
| 10 | Breadboard | 400-tie or 830-tie, solderless | 1 | $2–5 | $2–5 | For prototyping |
| 11 | DC Barrel Jack | 5.5mm×2.1mm, female, panel mount | 1 | <$1 | <$1 | To connect PSU cable |
| 12 | JST SM Connectors | 3-pin, male+female pairs | 2–5 | $0.50 | $1–3 | Optional LED strip connectors |

---

## Optional Components

| # | Component | Specification | Qty | Est. Unit Cost | Est. Total | Notes |
|---|---|---|---|---|---|---|
| 13 | Enclosure / Project Box | Plastic or metal, suitable size | 1 | $5–15 | $5–15 | For permanent installation |
| 14 | PCB | Custom or perfboard for permanent build | 1 | $2–10 | $2–10 | Optional |
| 15 | Heat Shrink Tubing | Assorted sizes | 1 pack | $3–5 | $3–5 | For insulating wire joints |
| 16 | WAGO Lever Connectors | 3-way or 5-way | 5–10 | $0.50 | $2–5 | For clean wire connections |
| 17 | Microphone Module | MAX4466 or INMP441, for audio-reactive | 1 | $3–8 | $3–8 | Optional for music effects |

---

## Tools Required

| Tool | Purpose | Est. Cost (if buying) |
|---|---|---|
| Multimeter | Verify voltages, test connections | $10–30 |
| USB Cable (data-capable) | Flash ESP32 firmware | $3–10 |
| Wire strippers | Prepare wires | $5–15 |
| Soldering iron (optional) | Permanent connections | $15–50 |
| Hot glue gun (optional) | Mounting and strain relief | $5–15 |

---

## Total Estimated Cost

| Scenario | Components | Estimated Cost |
|---|---|---|
| Minimal prototype (1m strip) | Items 1–7, 8–11 | **$25–45** |
| Standard build (5m strip) | Items 1–12 | **$35–65** |
| Full build with enclosure | All items 1–16 | **$50–90** |

> Prices for budget components from AliExpress/eBay. US retailers (Amazon, SparkFun, Adafruit) cost more but arrive faster.

---

## Purchase Links / Where to Buy

### Budget (AliExpress / eBay)
- Search the terms in the table above on AliExpress or eBay
- Allow 2–4 weeks shipping from Asia
- Buy 2–3 of each small component (resistors, capacitors) for spares

### Mid-Range (Amazon)
- All components are available on Amazon
- Search for exact model numbers (ESP32 DevKit V1, LM2596, BSS138 level shifter)
- Prime shipping available for most items

### US Specialty Retailers
- **Adafruit** ([adafruit.com](https://www.adafruit.com)): Quality components with documentation
- **SparkFun** ([sparkfun.com](https://www.sparkfun.com)): Well-documented breakout boards
- **Mouser / DigiKey**: Professional components with datasheets

---

## Component Notes

### ESP32 DevKit V1 Variants
The board comes in two USB chip variants — both work equally well:
- **CP2102 variant**: More commonly available, slightly more reliable
- **CH340 variant**: Budget option, requires different driver

### WS2815 Strip Options
- **IP30** (bare/no waterproofing): For indoor use, easiest to connect
- **IP65** (silicone coated): Water resistant, for outdoor or humid environments
- **IP67** (fully encased)**: Submersible, more difficult to connect

### Power Supply Safety
Choose a **safety-certified** switching power supply (CE or UL marking) for mains-powered installations. Uncertified PSUs from unknown manufacturers can be fire hazards.
