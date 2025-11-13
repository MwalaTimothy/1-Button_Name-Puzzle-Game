#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <U8g2_for_Adafruit_GFX.h>

// ========== OLED CONFIG ==========
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
U8G2_FOR_ADAFRUIT_GFX u8g2_for_adafruit_gfx;

// ========== BUTTON CONFIG ==========
#define BUTTON_PIN 7
#define DEBOUNCE_DELAY 50
#define DOUBLE_PRESS_DELAY 400
#define LONG_PRESS_TIME 1000

// ========== VARIABLES ==========
unsigned long lastDebounceTime = 0;
unsigned long lastPressTime = 0;
bool buttonState = HIGH;
bool lastButtonState = HIGH;

bool longPressHandled = false;
bool singlePending = false;
unsigned long lastReleaseTime = 0;

char currentLetter = 'a';
String nameBuffer = "";

// ===== Helper Functions =====
void updateDisplay() {
  display.clearDisplay();
  
  // Use U8g2 fonts for better text rendering
  u8g2_for_adafruit_gfx.setFont(u8g2_font_helvB12_tf);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  u8g2_for_adafruit_gfx.setCursor(0, 14);
  u8g2_for_adafruit_gfx.print("Sel: ");
  u8g2_for_adafruit_gfx.print(currentLetter);

  u8g2_for_adafruit_gfx.setFont(u8g2_font_helvR08_tf);
  u8g2_for_adafruit_gfx.setCursor(0, 30);
  u8g2_for_adafruit_gfx.print("Text:");
  u8g2_for_adafruit_gfx.setCursor(0, 45);
  u8g2_for_adafruit_gfx.print(nameBuffer);
  
  display.display();
}

void addLetter() {
  nameBuffer += currentLetter;
  Serial.print("Added: ");
  Serial.println(currentLetter);
  updateDisplay();
}

void addSpace() {
  nameBuffer += " ";
  Serial.println("Added space");
  updateDisplay();
}

void deleteLetter() {
  if (nameBuffer.length() > 0) {
    nameBuffer.remove(nameBuffer.length() - 1);
    Serial.println("Deleted last char");
  }
  updateDisplay();
}

// ===== SETUP =====
void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    for (;;);
  }

  // Initialize U8g2 for Adafruit GFX
  u8g2_for_adafruit_gfx.begin(display);

  display.clearDisplay();
  u8g2_for_adafruit_gfx.setFont(u8g2_font_helvR10_tf);
  u8g2_for_adafruit_gfx.setForegroundColor(SSD1306_WHITE);
  u8g2_for_adafruit_gfx.setCursor(10, 35);
  u8g2_for_adafruit_gfx.println("Typing Ready...");
  display.display();

  delay(1000);
  updateDisplay();
}

// ===== LOOP =====
void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  // Debounce
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        lastPressTime = millis();
        longPressHandled = false;
      } else {
        unsigned long pressDuration = millis() - lastPressTime;

        if (pressDuration < LONG_PRESS_TIME) {
          if ((millis() - lastReleaseTime) < DOUBLE_PRESS_DELAY) {
            // Double press detected - cycle to next letter
            singlePending = false;
            currentLetter++;
            if (currentLetter > 'z') currentLetter = 'a';
            Serial.print("Next letter: ");
            Serial.println(currentLetter);
            updateDisplay();
          } else {
            // Single press pending - will add letter
            singlePending = true;
          }
          lastReleaseTime = millis();
        }
      }
    }
  }

  // Handle single press after timeout - add current letter
  if (singlePending && (millis() - lastReleaseTime) > DOUBLE_PRESS_DELAY) {
    addLetter();
    singlePending = false;
  }

  // Long press delete
  if (buttonState == LOW && !longPressHandled && (millis() - lastPressTime) > LONG_PRESS_TIME) {
    longPressHandled = true;
    deleteLetter();
  }

  lastButtonState = reading;
}
