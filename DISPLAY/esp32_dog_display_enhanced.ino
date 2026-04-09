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

// Animation variables
int imageY = 16;
int direction = 1;
unsigned long lastUpdate = 0;
const int updateInterval = 50; // milliseconds

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 TFT Display - Enhanced Dog Image");
  
  // Initialize TFT display
  tft.initR(INITR_BLACKTAB); // Use INITR_GREENTAB if you have a green tab display
  
  Serial.println("TFT initialized");
  
  // Set rotation (0-3)
  tft.setRotation(0);
  
  // Clear screen with a nice background
  tft.fillScreen(ST77XX_CYAN);
  
  // Display welcome message
  displayWelcomeText();
  delay(2000);
  
  // Clear and display the dog image
  tft.fillScreen(ST77XX_WHITE);
  displayDogImage(0, imageY);
  
  Serial.println("Image displayed!");
}

void loop() {
  // Optional: Add a simple bouncing animation
  // Uncomment to enable
  /*
  unsigned long currentTime = millis();
  
  if (currentTime - lastUpdate >= updateInterval) {
    lastUpdate = currentTime;
    
    // Bounce the image up and down
    imageY += direction;
    
    if (imageY > 32 || imageY < 0) {
      direction = -direction;
    }
    
    // Redraw
    tft.fillScreen(ST77XX_WHITE);
    displayDogImage(0, imageY);
  }
  */
  
  delay(100);
}

void displayWelcomeText() {
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 60);
  tft.println("Hello!");
  
  tft.setTextSize(1);
  tft.setCursor(15, 90);
  tft.println("Loading image...");
}

void displayDogImage(int16_t x, int16_t y) {
  // Draw the image from PROGMEM
  drawImageFromProgmem(x, y, DOG_IMAGE_WIDTH, DOG_IMAGE_HEIGHT, dogImage);
  
  // Add a label below the image
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setCursor(35, 150);
  tft.println("Good Dog!");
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
