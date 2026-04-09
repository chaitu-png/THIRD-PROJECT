# ESP32 + ST7735 TFT Display - Dog Image Project

This project displays a dog image on a 1.8" ST7735 TFT display using an ESP32.

## Hardware Requirements

- ESP32 Development Board
- 1.8" ST7735 TFT LCD Display (128x160 pixels)
- Connecting wires

## Pin Connections

| TFT Pin | ESP32 Pin |
|---------|-----------|
| VCC     | 3.3V      |
| GND     | GND       |
| CS      | GPIO 15   |
| RESET   | GPIO 22   |
| DC      | GPIO 21   |
| MOSI    | GPIO 23   |
| SCK     | GPIO 18   |
| LED     | 3.3V      |

**Note:** MOSI and SCK use the default SPI pins on ESP32.

## Software Requirements

### Arduino IDE Libraries
Install these libraries via Arduino Library Manager:
1. **Adafruit GFX Library** by Adafruit
2. **Adafruit ST7735 and ST7789 Library** by Adafruit

## Files Included

1. **dog_image.h** - Image data in RGB565 format (128x128 pixels)
2. **esp32_dog_display.ino** - Basic sketch to display the image
3. **esp32_dog_display_enhanced.ino** - Enhanced version with welcome text

## Installation Instructions

### Method 1: Using Arduino IDE

1. Install the required libraries (see Software Requirements)
2. Create a new folder called `esp32_dog_display` in your Arduino sketches folder
3. Copy `esp32_dog_display.ino` and `dog_image.h` to this folder
4. Open `esp32_dog_display.ino` in Arduino IDE
5. Select your ESP32 board: Tools → Board → ESP32 Arduino → ESP32 Dev Module
6. Select the correct COM port: Tools → Port
7. Upload the sketch

### Method 2: Using PlatformIO

1. Create a new PlatformIO project for ESP32
2. Add to `platformio.ini`:
   ```ini
   [env:esp32dev]
   platform = espressif32
   board = esp32dev
   framework = arduino
   lib_deps = 
       adafruit/Adafruit GFX Library
       adafruit/Adafruit ST7735 and ST7789 Library
   ```
3. Copy the `.ino` file to `src/main.cpp` (rename if needed)
4. Copy `dog_image.h` to the `src/` folder
5. Build and upload

## Display Configuration

If your display doesn't work correctly, try changing the initialization line:

```cpp
tft.initR(INITR_BLACKTAB);  // For black tab displays (most common)
```

to one of these:

```cpp
tft.initR(INITR_GREENTAB);  // For green tab displays
tft.initR(INITR_REDTAB);    // For red tab displays
tft.initR(INITR_144GREENTAB); // For 1.44" displays
```

## Customization

### To use your own image:

1. Install Python and PIL (Pillow):
   ```bash
   pip install Pillow
   ```

2. Use the provided Python script `image_to_rgb565.py`:
   ```python
   from PIL import Image
   # See the script for full code
   ```

3. Replace `dog_image.h` with your new generated header file

### Adjust image position:

In the code, modify these values:
```cpp
int16_t x = 0;  // X position
int16_t y = 16; // Y position
```

### Screen rotation:

Change the rotation (0-3):
```cpp
tft.setRotation(0);  // 0, 1, 2, or 3
```

## Troubleshooting

### Display shows nothing:
- Check all wiring connections
- Verify power supply (3.3V or 5V depending on your display)
- Try different initialization modes (BLACKTAB, GREENTAB, etc.)
- Check if the backlight LED is connected

### Colors look wrong:
- The image is in RGB565 format - some color accuracy is lost
- Try adjusting the conversion script

### Display is upside down:
- Change `tft.setRotation(0)` to a different value (1, 2, or 3)

### Out of memory error:
- The image uses 32KB of flash memory (PROGMEM)
- ESP32 has plenty of flash, but if issues occur, reduce image size

## Memory Usage

- Image size: 128x128 pixels
- Format: RGB565 (2 bytes per pixel)
- Total: 32,768 bytes stored in PROGMEM (flash memory)

## Features

### Basic Version (esp32_dog_display.ino):
- Simple static image display
- Minimal code
- Good for learning

### Enhanced Version (esp32_dog_display_enhanced.ino):
- Welcome screen
- Text labels
- Optional bouncing animation (commented out)
- More visual effects

## License

Free to use for personal and commercial projects.

## Credits

- Image source: JoyPixels.com
- Adafruit libraries for TFT display support
