#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include "dog_image.h"

// Pin definitions for ESP32
#define TFT_CS     15
#define TFT_RST    22
#define TFT_DC     21

// Create TFT object
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 TFT Display - Dog Image");
  
  // Initialize TFT display
  // Use initR(INITR_BLACKTAB) for black tab 1.8" displays
  // Or initR(INITR_GREENTAB) for green tab displays
  tft.initR(INITR_BLACKTAB);
  
  Serial.println("TFT initialized");
  
  // Set rotation (0-3)
  tft.setRotation(0);
  
  // Fill screen with white background
  tft.fillScreen(ST77XX_WHITE);
  
  // Display the dog image
  displayDogImage();
  
  Serial.println("Image displayed!");
}

void loop() {
  // Nothing to do in loop - image is static
  delay(1000);
}

void displayDogImage() {
  // Calculate position to center the image on screen
  // ST7735 1.8" display is typically 128x160 pixels
  int16_t x = 0;  // X position (centered horizontally)
  int16_t y = 16; // Y position (centered vertically with some offset)
  
  // Draw the image from PROGMEM
  drawImageFromProgmem(x, y, DOG_IMAGE_WIDTH, DOG_IMAGE_HEIGHT, dogImage);
}

void drawImageFromProgmem(int16_t x, int16_t y, uint16_t w, uint16_t h, const uint16_t *image) {
  // Set the drawing window
  tft.setAddrWindow(x, y, w, h);
  
  // Stream pixels from PROGMEM to display
  uint16_t pixel;
  for (uint16_t i = 0; i < w * h; i++) {
    pixel = pgm_read_word(&image[i]);
    tft.pushColor(pixel);
  }
}
