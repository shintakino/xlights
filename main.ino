#include <FastLED.h>

// ------------------------------------
// CONFIGURATION
// ------------------------------------
#define DATA_PIN    6       // Pin connected to data line of LED strip
#define LED_TYPE    WS2812B // Type of LED strip (WS2812, WS2811, etc.)
#define COLOR_ORDER GRB     // Color order of the strip
#define NUM_LEDS    50      // Number of LEDs in your strip
#define BAUD_RATE   115200  // Serial baud rate (Must match xLights)
#define BRIGHTNESS  255     // Max brightness (0-255)

// ------------------------------------
// GLOBALS
// ------------------------------------
CRGB leds[NUM_LEDS];

void setup() {
  // Initialize Serial
  Serial.begin(BAUD_RATE);
  // Wait for serial to be ready (optional, good for some boards)
  // while (!Serial) {} 

  // Initialize FastLED
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  
  // Clear LEDs initially
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

void loop() {
  // We wait for the serial buffer to have enough data for the whole frame
  // Formula: 3 bytes per LED (Red, Green, Blue)
  if (Serial.available() >= NUM_LEDS * 3) {
    // Read data for each LED
    for (int i = 0; i < NUM_LEDS; i++) {
        // Read 3 bytes: R, G, B (depending on xLights output, usually RGB)
        // Note: xLights sends raw RGB data. FastLED will handle mapping to GRB 
        // if COLOR_ORDER is set correctly.
        Serial.readBytes((char*)&leds[i], 3);
    }
    
    // Display the frame
    FastLED.show();
  }
}
