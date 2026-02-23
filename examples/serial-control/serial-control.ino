/*
 * serial-control.ino
 *
 * Serial command interface for WS2815 LED strip on ESP32.
 * Control LEDs from Serial Monitor or any terminal / serial tool.
 *
 * Hardware:
 *   - ESP32 DevKit V1
 *   - WS2815 12V LED strip
 *   - 4-channel logic level shifter (3.3V → 5V)
 *   - 470Ω resistor on data line
 *
 * Library: FastLED (install via Arduino Library Manager)
 *
 * Serial Commands (115200 baud, newline terminated):
 *   color R G B         Set all LEDs to RGB color (0–255 each)
 *                       Example: color 255 0 0
 *   brightness N        Set brightness (0–255)
 *                       Example: brightness 128
 *   effect rainbow      Start rainbow animation
 *   effect fire         Start fire animation
 *   effect off          Turn off LEDs
 *   status              Print current settings
 *   help                Print command list
 */

#include <FastLED.h>

// ── LED Configuration ─────────────────────────────────────────────────────────
#define DATA_PIN    2
#define NUM_LEDS    60       // Change to match your strip length
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB
#define BRIGHTNESS  50
// ─────────────────────────────────────────────────────────────────────────────

CRGB leds[NUM_LEDS];

uint8_t currentBrightness = BRIGHTNESS;
String  currentEffect = "off";
CRGB    currentColor = CRGB::Black;
uint8_t hue = 0;

void setup() {
  Serial.begin(115200);

  delay(500);

  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS)
         .setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(currentBrightness);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();

  printHelp();
}

void loop() {
  // Handle serial input
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() > 0) {
      processCommand(cmd);
    }
  }

  // Run current effect
  if (currentEffect == "rainbow") {
    fill_rainbow(leds, NUM_LEDS, hue++, 7);
    FastLED.show();
    delay(20);
  } else if (currentEffect == "fire") {
    runFire();
  }
}

// ── Command Processing ────────────────────────────────────────────────────────

void processCommand(String cmd) {
  cmd.toLowerCase();

  if (cmd.startsWith("color ")) {
    int r, g, b;
    if (sscanf(cmd.c_str(), "color %d %d %d", &r, &g, &b) == 3) {
      r = constrain(r, 0, 255);
      g = constrain(g, 0, 255);
      b = constrain(b, 0, 255);
      currentColor = CRGB(r, g, b);
      currentEffect = "solid";
      fill_solid(leds, NUM_LEDS, currentColor);
      FastLED.show();
      Serial.printf("Color set: R=%d G=%d B=%d\n", r, g, b);
    } else {
      Serial.println("Usage: color R G B  (e.g., color 255 0 0)");
    }

  } else if (cmd.startsWith("brightness ")) {
    int val;
    if (sscanf(cmd.c_str(), "brightness %d", &val) == 1) {
      currentBrightness = constrain(val, 0, 255);
      FastLED.setBrightness(currentBrightness);
      FastLED.show();
      Serial.printf("Brightness set to %d\n", currentBrightness);
    } else {
      Serial.println("Usage: brightness N  (0-255)");
    }

  } else if (cmd == "effect rainbow") {
    currentEffect = "rainbow";
    Serial.println("Effect: rainbow");

  } else if (cmd == "effect fire") {
    currentEffect = "fire";
    Serial.println("Effect: fire");

  } else if (cmd == "effect off") {
    currentEffect = "off";
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    Serial.println("LEDs off");

  } else if (cmd == "status") {
    Serial.printf("LEDs: %d  Brightness: %d  Effect: %s\n",
                  NUM_LEDS, currentBrightness, currentEffect.c_str());

  } else if (cmd == "help") {
    printHelp();

  } else {
    Serial.print("Unknown command: ");
    Serial.println(cmd);
    Serial.println("Type 'help' for available commands.");
  }
}

// ── Effects ───────────────────────────────────────────────────────────────────

void runFire() {
  static byte heat[NUM_LEDS];

  // Cool down each cell
  for (int i = 0; i < NUM_LEDS; i++) {
    heat[i] = qsub8(heat[i], random8(0, 55));
  }

  // Drift heat upward
  for (int i = NUM_LEDS - 1; i >= 2; i--) {
    heat[i] = (heat[i - 1] + heat[i - 2] + heat[i - 2]) / 3;
  }

  // Randomly ignite sparks at the bottom
  if (random8() < 120) {
    int pos = random8(7);
    heat[pos] = qadd8(heat[pos], random8(160, 255));
  }

  // Convert heat to LED colors
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = HeatColor(heat[i]);
  }
  FastLED.show();
  delay(15);
}

void printHelp() {
  Serial.println();
  Serial.println("=== WS2815 Serial Control ===");
  Serial.println("Commands:");
  Serial.println("  color R G B     - Set color (e.g., color 255 0 0)");
  Serial.println("  brightness N    - Set brightness 0-255 (e.g., brightness 128)");
  Serial.println("  effect rainbow  - Rainbow animation");
  Serial.println("  effect fire     - Fire animation");
  Serial.println("  effect off      - Turn off");
  Serial.println("  status          - Show current settings");
  Serial.println("  help            - Show this list");
  Serial.println();
}
