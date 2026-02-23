/*
 * basic-test.ino
 * 
 * Simple FastLED test sketch for WS2815 LED strip on ESP32.
 * Use this to verify your hardware is wired correctly before flashing WLED.
 *
 * Hardware:
 *   - ESP32 DevKit V1
 *   - WS2815 12V LED strip
 *   - 4-channel logic level shifter (3.3V → 5V)
 *   - 470Ω resistor on data line
 *
 * Library: FastLED (install via Arduino Library Manager)
 *
 * Wiring:
 *   ESP32 GPIO2 → 470Ω → Level Shifter LV1 → Level Shifter HV1 → WS2815 DATA
 *
 * Usage:
 *   1. Install the FastLED library in Arduino IDE (Sketch → Include Library → Manage Libraries)
 *   2. Set your LED count in NUM_LEDS below
 *   3. Upload this sketch to your ESP32
 *   4. Observe the LED strip cycling through colors
 */

#include <FastLED.h>

// ── Configuration ────────────────────────────────────────────────────────────
#define DATA_PIN    2        // GPIO pin connected to LED data line
#define NUM_LEDS    60       // Number of LEDs in your strip (change this!)
#define LED_TYPE    WS2812B  // WS2815 uses the same protocol as WS2812B
#define COLOR_ORDER GRB      // WS2815 default color order
#define BRIGHTNESS  50       // 0–255 (start low to avoid overloading PSU)
// ─────────────────────────────────────────────────────────────────────────────

CRGB leds[NUM_LEDS];

void setup() {
  Serial.begin(115200);
  Serial.println("WS2815 basic test starting...");

  // Add a short delay to let power supply stabilize
  delay(500);

  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS)
         .setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);

  Serial.print("Initialized ");
  Serial.print(NUM_LEDS);
  Serial.print(" LEDs on GPIO ");
  Serial.println(DATA_PIN);
}

void loop() {
  Serial.println("Test 1: All RED");
  fillSolid(CRGB::Red);
  delay(2000);

  Serial.println("Test 2: All GREEN");
  fillSolid(CRGB::Green);
  delay(2000);

  Serial.println("Test 3: All BLUE");
  fillSolid(CRGB::Blue);
  delay(2000);

  Serial.println("Test 4: All WHITE");
  fillSolid(CRGB::White);
  delay(2000);

  Serial.println("Test 5: Rainbow wipe");
  rainbowWipe(20);

  Serial.println("Test 6: All OFF");
  fillSolid(CRGB::Black);
  delay(1000);
}

// ── Helper functions ──────────────────────────────────────────────────────────

void fillSolid(CRGB color) {
  fill_solid(leds, NUM_LEDS, color);
  FastLED.show();
}

void rainbowWipe(uint8_t delayMs) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CHSV((i * 256 / NUM_LEDS), 255, 255);
    FastLED.show();
    delay(delayMs);
  }
  delay(1000);
}
