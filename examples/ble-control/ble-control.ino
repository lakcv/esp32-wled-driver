/*
 * ble-control.ino
 *
 * BLE (Bluetooth Low Energy) control example for WS2815 LED strip on ESP32.
 * Control LED color and brightness via BLE from a phone or computer.
 *
 * Hardware:
 *   - ESP32 DevKit V1
 *   - WS2815 12V LED strip
 *   - 4-channel logic level shifter (3.3V → 5V)
 *   - 470Ω resistor on data line
 *
 * Libraries required (install via Arduino Library Manager):
 *   - FastLED
 *   - ArduinoBLE (by Arduino)
 *
 * BLE Protocol:
 *   Service UUID:       19B10000-E8F2-537E-4F6C-D104768A1214
 *   Characteristic UUID (RGB color): 19B10001-E8F2-537E-4F6C-D104768A1214
 *     Write 3 bytes: [R, G, B] (0–255 each)
 *   Characteristic UUID (brightness): 19B10002-E8F2-537E-4F6C-D104768A1214
 *     Write 1 byte: brightness value (0–255)
 *
 * Usage with BLE scanner app (e.g., "nRF Connect"):
 *   1. Upload sketch, open Serial Monitor at 115200 baud
 *   2. Connect to "WS2815-Control" BLE device
 *   3. Write to the color characteristic: e.g., 0xFF 0x00 0x00 for full red
 *   4. Write to brightness characteristic: e.g., 0x80 for 50% brightness
 */

#include <FastLED.h>
#include <ArduinoBLE.h>

// ── LED Configuration ─────────────────────────────────────────────────────────
#define DATA_PIN    2
#define NUM_LEDS    60       // Change to match your strip length
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB
#define BRIGHTNESS  50
// ─────────────────────────────────────────────────────────────────────────────

CRGB leds[NUM_LEDS];

// ── BLE Service and Characteristics ──────────────────────────────────────────
BLEService ledService("19B10000-E8F2-537E-4F6C-D104768A1214");

BLECharacteristic colorChar(
  "19B10001-E8F2-537E-4F6C-D104768A1214",
  BLEWrite,
  3  // 3 bytes: R, G, B
);

BLEByteCharacteristic brightnessChar(
  "19B10002-E8F2-537E-4F6C-D104768A1214",
  BLEWrite
);
// ─────────────────────────────────────────────────────────────────────────────

uint8_t currentBrightness = BRIGHTNESS;
CRGB currentColor = CRGB::White;

void setup() {
  Serial.begin(115200);
  Serial.println("WS2815 BLE Control starting...");

  delay(500);

  // Initialize FastLED
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS)
         .setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(currentBrightness);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();

  // Initialize BLE
  if (!BLE.begin()) {
    Serial.println("ERROR: Failed to start BLE!");
    while (true);
  }

  BLE.setLocalName("WS2815-Control");
  BLE.setAdvertisedService(ledService);

  ledService.addCharacteristic(colorChar);
  ledService.addCharacteristic(brightnessChar);
  BLE.addService(ledService);

  BLE.advertise();

  Serial.println("BLE advertising started. Device name: WS2815-Control");
  Serial.println("Connect with a BLE scanner app to control the LEDs.");
}

void loop() {
  BLEDevice central = BLE.central();

  if (central) {
    Serial.print("BLE device connected: ");
    Serial.println(central.address());

    while (central.connected()) {
      // Handle color writes: [R, G, B]
      if (colorChar.written()) {
        uint8_t buf[3] = {0, 0, 0};
        colorChar.readValue(buf, 3);
        currentColor = CRGB(buf[0], buf[1], buf[2]);
        Serial.print("Color set to R=");
        Serial.print(buf[0]);
        Serial.print(" G=");
        Serial.print(buf[1]);
        Serial.print(" B=");
        Serial.println(buf[2]);
        fill_solid(leds, NUM_LEDS, currentColor);
        FastLED.show();
      }

      // Handle brightness writes: single byte 0–255
      if (brightnessChar.written()) {
        currentBrightness = brightnessChar.value();
        Serial.print("Brightness set to ");
        Serial.println(currentBrightness);
        FastLED.setBrightness(currentBrightness);
        FastLED.show();
      }
    }

    Serial.print("BLE device disconnected: ");
    Serial.println(central.address());
  }
}
