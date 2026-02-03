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
