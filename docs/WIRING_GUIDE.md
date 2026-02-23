# Wiring Guide

## Overview

This guide explains how to connect all components together for the WS2815 LED strip controller project.

> ⚠️ **Safety Warning:** Work with power disconnected until all wiring is complete. 12V will not electrocute you under normal circumstances, but short circuits can damage components and cause fires. Double-check all connections before applying power.

---

## Components to Connect

1. 12V Power Supply
2. WS2815 LED Strip
3. Buck Converter (12V → 5V)
4. ESP32 DevKit V1
5. 4-Channel Level Shifter
6. 470Ω Resistor
7. 1000µF Capacitor

---

## Critical Rule: Common Ground

> ⚠️ **All components must share a common ground (GND).** Failing to connect grounds together is the #1 cause of this project not working.

The ground from the power supply, the LED strip, the level shifter, and the ESP32 must all be connected together at a single point (or a shared ground bus).

---

## ASCII Wiring Diagram

```
  ┌─────────────────────────────────────────────────────────────────────┐
  │                       12V Power Supply                              │
  │                    +12V ────────────────────────────────────┐       │
  │                    GND  ─────────────────────────────────┐  │       │
  └─────────────────────────────────────────────────────────│──│───────┘
                                                            │  │
              ┌─────────────────────────────────────────────│──│──┐
              │  1000µF Cap (across PSU output)             │  │  │
              │  + ────────────────────────────────────────────│──┘
              │  - ─────────────────────────────────────────│──┘
              └─────────────────────────────────────────────│──────────┘
                                                            │
  ┌─────────────────────────────────┐                       │
  │       Buck Converter            │      ┌────────────────│──┐
  │  IN+  ◄─────────── +12V ────────┼──────┤ WS2815 Strip   │  │
  │  IN-  ◄─────────── GND  ────────┤      │ +12V ◄─────────┘  │
  │  OUT+ ──► 5V ───────────────────┤      │ GND  ◄────────────┤ (common GND)
  │  OUT- ──► GND (common) ─────────┘      │ DATA ◄── HV1 ─────┤ (from level shifter)
  └─────────────────────────────────┘      │ BKUP ◄── DATA (or GND)            │
                                           └────────────────────────────────────┘
         ┌──────────────────────────────┐
         │       ESP32 DevKit V1        │
    5V ──┤ 5V                           │
   GND ──┤ GND                          │
         │ GPIO2 ──► 470Ω ──► LV1       │
   3.3V ─┤ 3V3 ──► Level Shifter LV    │
         └──────────────────────────────┘

         ┌──────────────────────────────┐
         │    4-CH Level Shifter        │
    LV  ◄┤ LV ◄─── ESP32 3.3V          │
    HV  ◄┤ HV ◄─── Buck OUT+ (5V)      │
   GND  ◄┤ GND ◄── Common GND          │
   LV1  ◄┤ LV1 ◄── 470Ω ◄── GPIO2     │
         │ HV1 ──► WS2815 DATA         │
         └──────────────────────────────┘
```

---

## Step-by-Step Wiring

### Step 1: Set Up the Buck Converter

1. Connect **12V+** from the power supply to the **IN+** terminal of the buck converter
2. Connect **12V GND** from the power supply to the **IN-** terminal of the buck converter
3. If the output is adjustable, power it up alone and use a multimeter to adjust the output potentiometer until **OUT+** reads **5.0V**
4. Power off before proceeding

### Step 2: Connect Power Supply to LED Strip

1. Connect **12V+** (positive) to the **+12V** input of the WS2815 strip
2. Connect **GND** (negative) to the **GND** wire of the WS2815 strip
3. If using a long strip (>1m), also connect power at the end of the strip to avoid voltage drop

### Step 3: Wire the 1000µF Capacitor

1. Connect the **positive (+)** leg of the capacitor to the **+12V** power rail
2. Connect the **negative (−)** leg to the **GND** rail
3. This capacitor absorbs power surges when the strip first powers on

> ⚠️ **Polarity warning:** Electrolytic capacitors are polarized. The negative leg is usually marked with a stripe and/or shorter lead. Reversing polarity will destroy the capacitor.

### Step 4: Power the ESP32

1. Connect the **5V output** from the buck converter to the **5V pin** on the ESP32
2. Connect the **GND output** from the buck converter to a **GND pin** on the ESP32

> You can also power the ESP32 via USB during development. If using USB, do NOT also connect the 5V pin to the buck converter simultaneously — use one or the other.

### Step 5: Wire the Level Shifter

1. Connect **ESP32 3.3V** → Level Shifter **LV** pin
2. Connect **5V** (from buck converter) → Level Shifter **HV** pin
3. Connect **GND** → Level Shifter **GND** pin (common ground)
4. Connect **ESP32 GPIO2** → **470Ω resistor** → Level Shifter **LV1**
5. Connect Level Shifter **HV1** → **WS2815 data line**

### Step 6: Connect WS2815 Backup Data Line

The WS2815 has a backup data wire (usually blue). This provides redundancy if one LED fails.

- Connect the **backup data wire** to the **data wire** (same signal, both connected to HV1) for maximum reliability, **OR**
- Connect it to **GND** if you do not need the backup feature

### Step 7: Verify Common Ground

Before powering on, verify that **all grounds are connected**:
- Power supply GND
- Buck converter OUT−
- ESP32 GND
- Level shifter GND
- WS2815 GND

---

## Pin Reference Table

| From | To | Notes |
|---|---|---|
| PSU +12V | WS2815 +12V | Main LED power |
| PSU +12V | Buck IN+ | For ESP32 power |
| PSU GND | WS2815 GND | Common ground |
| PSU GND | Buck IN− | Common ground |
| Buck OUT+ (5V) | ESP32 5V | Power ESP32 |
| Buck OUT+ (5V) | Level Shifter HV | Signal reference |
| Buck OUT− | ESP32 GND | Common ground |
| Buck OUT− | Level Shifter GND | Common ground |
| ESP32 3.3V | Level Shifter LV | Signal reference |
| ESP32 GPIO2 | 470Ω resistor in | Data signal |
| 470Ω resistor out | Level Shifter LV1 | Data (3.3V) |
| Level Shifter HV1 | WS2815 Data | Data (5V) |
| WS2815 Backup | WS2815 Data (or GND) | Redundancy wire |
| 1000µF Cap + | PSU +12V rail | Surge protection |
| 1000µF Cap − | PSU GND rail | Surge protection |

---

## Power for Multiple LED Segments

If you are driving multiple strips or segments:

- Each strip needs its **own power injection** from the PSU
- All data lines go through the level shifter (use LV2/HV2, LV3/HV3 for additional channels)
- All grounds remain common

---

## Troubleshooting Wiring Issues

| Symptom | Likely Cause |
|---|---|
| Nothing lights up | No power to ESP32, no common ground, or data not reaching strip |
| Only first LED works | Level shifter not powered (HV pin disconnected or 5V missing) |
| Flickering | Insufficient power, missing capacitor, or loose connection |
| Random colors | Missing 470Ω resistor or noisy data line |
| Short flash then off | Wrong color order or configuration issue (not a wiring issue) |

> Full troubleshooting reference: [TROUBLESHOOTING.md](TROUBLESHOOTING.md)
