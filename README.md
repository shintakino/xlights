# Arduino Nano xLights Controller

This project allows you to use an Arduino Nano to control WS2812B (Neopixel) LED strips using xLights via the "Generic Serial" protocol.

## Hardware Setup

1.  **Arduino Nano**: Connect to your PC via USB.
2.  **LED Strip (WS2812B)**:
    -   **DATA Pin**: Connect to Arduino **Pin 6** (Configurable in code).
    -   **GND**: Connect to Arduino **GND**.
    -   **5V**: Connect to External 5V Power Supply (Recommended for >20 LEDs).
3.  **Power**: Connect the Ground of the external power supply to the Arduino Ground.

## Software Setup

### 1. Arduino IDE
1.  Install [Arduino IDE](https://www.arduino.cc/en/software).
2.  Install the **FastLED** library:
    -   Go to `Sketch` -> `Include Library` -> `Manage Libraries...`.
    -   Search for "FastLED" and click Install.
3.  Open `main.ino`.
4.  **Configuration**: Edit the definition at the top of the file to match your setup:
    ```cpp
    #define NUM_LEDS    50      // Change to your actual LED count
    #define DATA_PIN    6       // Change if you use a different pin
    ```
5.  Select your board: `Tools` -> `Board` -> `Arduino AVR Boards` -> `Arduino Nano`.
6.  Select your processor (usually ATmega328P or ATmega328P (Old Bootloader)).
7.  Select your Port.
8.  Upload the sketch.

### 2. xLights Configuration
1.  Open xLights.
2.  Go to the **Controllers** tab.
3.  Click **Add Controller** -> **Serial**.
4.  Configure the serial connection:
    -   **Name**: (Any name, e.g., "Nano")
    -   **Protocol**: `Generic Serial`
    -   **Port**: Select the COM port of your Arduino (same as in IDE).
    -   **Baud Rate**: `115200` (Must match `main.ino`).
    -   **Channels**: Calculate as `3 * NUM_LEDS`. (e.g., for 50 LEDs, 150 channels).
5.  Go to the **Layout** tab.
6.  Create a model (e.g., Single Line).
7.  Set the **Controller Connection** to the one you just created.
8.  Save Setup.

## Usage
1.  Ensure the xLights "Output to Lights" bulb icon is ON.
2.  Play a sequence or use the "Test" tab to send data to your LEDs.

## Setup for Standard (PWM) LEDs

If you want to control standard single-color LEDs or RGB LEDs (non-addressable) instead of WS2812B strips:

### 1. Hardware Setup (PWM)
1.  **Arduino Nano**: Connect to PC via USB.
2.  **LEDs**:
    -   Connect the positive leg (Anode) of the LED to a **PWM pin** (e.g., 3, 5, 6, 9, 10, 11) via a current-limiting resistor (e.g., 220Ω).
    -   Connect the negative leg (Cathode) to **GND**.
    -   *For RGB LEDs*: Connect each color leg to a separate PWM pin.
3.  **Note**: The provided code is configured for pins **3, 5, and 6** by default.

### 2. Software Setup (PWM)
1.  Open `pwm_led.ino` (NOT `main.ino`).
2.  **Configuration**: 
    -   Update the `ledPins[]` array in the code to match the pins you connected your LEDs to.
    -   Example: `const int ledPins[] = {3, 5, 6};` (Currently set for 3 channels).
3.  Upload the `pwm_led.ino` sketch.

### 3. xLights Configuration (PWM)
1.  Add a **Serial** controller as described in the general setup.
2.  **Channels**: Set this to the number of pins you defined. (e.g., if you have 3 LEDs on pins 3, 5, 6, set Channels to **3**).
3.  **Models**:
    -   Create a "Single Line" model or "Star" model.
    -   Set **# Strings** to the number of LEDs.
    -   Set **Nodes/String** to 1.
    -   If using RGB, map the 3 channels to the RGB colors in the Color property.

