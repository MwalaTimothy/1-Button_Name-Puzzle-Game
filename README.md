# 1-Button Name Puzzle Game

A simple text typing system for ESP32-C3 using a single button and an SSD1306 OLED display. Type letters by cycling through the alphabet with intuitive button controls.

## Features

- Type text using just one button
- Real-time display of current selection and typed text
- U8g2 fonts for clean, readable text rendering
- Debounced button input for reliable operation

## Hardware Requirements

- ESP32-C3 (Lolin C3 Mini)
- SSD1306 OLED Display (128x64, I2C)
- Push button connected to GPIO 7
- Pull-up resistor (internal pull-up enabled)

## Wiring

| Component | Pin |
|-----------|-----|
| Button | GPIO 7 |
| OLED SDA | GPIO 8 (default I2C SDA) |
| OLED SCL | GPIO 9 (default I2C SCL) |
| OLED Address | 0x3C |

## Button Controls

- **Single Press**: Add the currently selected letter to the text
- **Double Press**: Cycle to the next letter (a-z, wraps around)
- **Long Press** (1 second): Delete the last character

## Installation

### Using PlatformIO

1. Clone this repository

```bash
git clone https://github.com/MwalaTimothy/1-Button_Name-Puzzle-Game.git
cd 1-Button_Name-Puzzle-Game
```

2. Open in VS Code with PlatformIO extension installed

3. Build and upload

```bash
pio run --target upload
```

## Dependencies

The following libraries are automatically installed by PlatformIO:

- Adafruit GFX Library (^1.12.4)
- Adafruit SSD1306 (^2.5.13)
- U8g2_for_Adafruit_GFX (^1.8.0)

## Configuration

You can customize the following parameters in `src/main.cpp`:

```cpp
#define BUTTON_PIN 7              // GPIO pin for button
#define DEBOUNCE_DELAY 50         // Button debounce time (ms)
#define DOUBLE_PRESS_DELAY 400    // Time window for double press (ms)
#define LONG_PRESS_TIME 1000      // Long press duration (ms)
#define SCREEN_WIDTH 128          // OLED width
#define SCREEN_HEIGHT 64          // OLED height
```

## How It Works

1. On startup, the display shows "Typing Ready..." and the first letter 'a'
2. Double-press the button to cycle through letters (a→b→c...→z→a)
3. Single-press to add the current letter to your text
4. Long-press to delete the last character
5. The display shows both the currently selected letter and your typed text

## License

Open source - feel free to modify and use as needed.

## Author

Timothy Mwala
