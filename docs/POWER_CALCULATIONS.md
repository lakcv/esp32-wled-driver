# Power Calculations Guide

## Overview

Correctly sizing your power supply is critical for reliable operation and safety. This guide helps you calculate how much power your WS2815 LED strip will need.

---

## WS2815 Power Specifications

| Specification | Per LED | Per Meter (60 LEDs/m) |
|---|---|---|
| Voltage | 12V | 12V |
| Current (full white) | 15 mA | 900 mA (0.9A) |
| Current (typical use) | ~5 mA avg | ~300 mA (0.3A) |
| Power (full white) | 180 mW | 10.8W |
| Power (typical use) | ~60 mW avg | ~3.6W |

> **"Full white"** means all three RGB LEDs (R+G+B) at maximum brightness simultaneously.
> In practice, most effects use significantly less power than the theoretical maximum.

---

## Power Calculation Formula

### Maximum Power (Worst Case)

```
Total Current (A) = LED_count × 0.015 A
Total Power (W)   = Total Current × 12V
```

### Typical Power (Realistic Estimate)

```
Total Current (A) = LED_count × 0.005 A
Total Power (W)   = Total Current × 12V
```

---

## Power Requirements by Strip Length

For 60 LEDs/m WS2815 strips at 12V:

| Strip Length | LED Count | Max Current | Typical Current | Recommended PSU |
|---|---|---|---|---|
| 0.5m | 30 | 0.45A | 0.15A | 2A |
| 1m | 60 | 0.9A | 0.3A | 2A |
| 2m | 120 | 1.8A | 0.6A | 3A |
| 3m | 180 | 2.7A | 0.9A | 4A |
| 5m | 300 | 4.5A | 1.5A | 6A |
| 10m | 600 | 9.0A | 3.0A | 12A |

> **Rule of thumb:** Use a PSU rated at **≥ 2× the maximum theoretical current**. This provides headroom for power supply efficiency losses and ensures the PSU runs cool.

---

## Adding ESP32 Power Consumption

The ESP32 (via 5V buck converter) adds a small load:

| Component | Typical Current (at 12V) |
|---|---|
| ESP32 (WiFi active) | ~80 mA at 3.3V → ~25 mA at 12V |
| Buck converter losses | ~10 mA equivalent at 12V |
| **Total ESP32 overhead** | **~35 mA at 12V** |

This is small compared to LED power. Add ~0.1A to your PSU calculation to be safe.

---

## Power Supply Selection Guide

### Key Specifications to Look For

| Specification | What to Look For |
|---|---|
| Output Voltage | **12V DC** (not AC, not adjustable unless you plan to set it) |
| Output Current | ≥ 2× maximum LED current |
| Ripple & Noise | < 100 mV (important for LED quality) |
| Regulation | ≤ ±5% voltage regulation |
| Safety Certification | CE, UL, or equivalent for your region |
| Connector | DC barrel jack (5.5mm×2.1mm standard) or screw terminals |

### Recommended PSU Sizes

| Use Case | Recommended PSU |
|---|---|
| Testing (≤1m strip) | 12V 2A (24W) |
| Standard home install (1–3m) | 12V 5A (60W) |
| Long strips (3–6m) | 12V 10A (120W) |
| Very long runs (6m+) | 12V 20A (240W) or multiple PSUs |

### PSU Types

| Type | Pros | Cons |
|---|---|---|
| Wall wart / power brick | Compact, plug-and-play | Lower current ratings |
| Open-frame switching supply | High current, efficient | Requires enclosure |
| DIN rail supply | Professional, reliable | More expensive |
| LED driver supply | Designed for LED loads | May lack flexibility |

---

## Voltage Drop Over Long Strips

For very long LED strips, voltage drops along the power wires can cause LEDs at the far end to be dimmer:

### Estimating Voltage Drop

```
Voltage Drop (V) = Current (A) × Wire_Resistance (Ω)
Wire_Resistance  = (2 × length_m × 0.017) / wire_cross_section_mm²
```

For 22 AWG wire (~0.33 mm²) over 5 meters carrying 4.5A:
```
Resistance = (2 × 5 × 0.017) / 0.33 = 0.515 Ω
Drop       = 4.5A × 0.515Ω = 2.3V
```
This means LEDs at the far end only receive ~9.7V instead of 12V — visible as dimming.

### Solutions for Long Runs

1. **Power injection at both ends:** Connect +12V and GND at the far end of the strip as well
2. **Use thicker wire:** 18 AWG or 16 AWG significantly reduces resistance
3. **Use multiple power supplies:** One PSU per segment
4. **Power injection every 2–3 meters:** For very long continuous strips

---

## Safety Considerations

### Power Supply Safety

- ✅ Use a regulated, filtered switching power supply
- ✅ Use a PSU rated for ≥ 2× your maximum load
- ✅ Ensure the PSU has overcurrent protection (fuse or circuit breaker)
- ✅ Keep the PSU in a well-ventilated area
- ✅ Use appropriately rated wire for the current load (see table below)
- ❌ Do not cover or enclose the PSU without ensuring adequate ventilation
- ❌ Do not connect mains (AC) voltage to LED strip terminals

### Wire Gauge Guide

| Current (Amps) | Minimum Wire Gauge |
|---|---|
| Up to 2A | 24 AWG |
| Up to 5A | 20 AWG |
| Up to 10A | 18 AWG |
| Up to 15A | 16 AWG |
| Up to 20A | 14 AWG |

### Fusing

For safety, add a fuse rated at 120–150% of your expected maximum current in series with the 12V positive line:

```
Example: 5A max expected current → use a 6A or 7A fuse
```

---

## WLED Power Limiting Feature

WLED has a built-in power limiter that automatically reduces LED brightness to stay within a set current limit:

1. Go to **Config → LED Preferences**
2. Set **Maximum Current** in milliamps (e.g., `4000` for 4A)
3. WLED will automatically dim all LEDs proportionally if the estimated current would exceed this limit

This is a software safety net — it does **not** replace a properly sized power supply.
