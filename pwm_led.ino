/*
 * PWM LED Controller for xLights
 * Controls standard LEDs (single color or RGB) using Arduino PWM pins.
 */

// ------------------------------------
// CONFIGURATION
// ------------------------------------
// Define the PWM pins you are using. 
// You can add more or remove them as needed.
// Standard PWM pins on Nano: 3, 5, 6, 9, 10, 11
const int ledPins[] = {3, 5, 6}; 
const int NUM_CHANNELS = sizeof(ledPins) / sizeof(ledPins[0]);

#define BAUD_RATE 115200

void setup() {
  Serial.begin(BAUD_RATE);
  
  // Initialize all configured pins as outputs
  for (int i = 0; i < NUM_CHANNELS; i++) {
    pinMode(ledPins[i], OUTPUT);
    analogWrite(ledPins[i], 0); // Turn off initially
  }
}

void loop() {
  // Wait for enough data for all channels
  if (Serial.available() >= NUM_CHANNELS) {
    // Read and set brightness for each channel
    for (int i = 0; i < NUM_CHANNELS; i++) {
      byte brightness = Serial.read();
      analogWrite(ledPins[i], brightness);
    }
  }
}
