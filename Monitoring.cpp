#include "Monitoring.h"

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MPU6050.h>
#include <Wire.h>

// MPU6050 setup
MPU6050 mpu;

// OLED display setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const unsigned char PROGMEM icon_alert[] = {
  0x00,0x0F,0xF0,0x00,
  0x00,0x3F,0xFC,0x00,
  0x00,0x78,0x1E,0x00,
  0x00,0xF0,0x0F,0x00,
  0x01,0xE0,0x07,0x80,
  0x03,0xC0,0x03,0xC0,
  0x07,0x80,0x01,0xE0,
  0x07,0x83,0xC1,0xE0,
  0x0F,0x07,0xE0,0xF0,
  0x0F,0x07,0xE0,0xF0,
  0x0F,0x00,0x00,0xF0,
  0x0F,0x00,0x00,0xF0,
  0x07,0x80,0x01,0xE0,
  0x07,0xC0,0x03,0xE0,
  0x03,0xE0,0x07,0xC0,
  0x01,0xF0,0x0F,0x80,
  0x00,0xF8,0x1F,0x00,
  0x00,0x7E,0x7E,0x00,
  0x00,0x3F,0xFC,0x00,
  0x00,0x0F,0xF0,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x01,0x80,0x00,
  0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00
};

Monitoring::Monitoring(){};
Monitoring::~Monitoring(){};

void Monitoring::initDisplay() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(2); // Larger text size
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(15, 25);
  display.println("Initialize");
  display.display();
}

void Monitoring::initMPU() {
  Wire.begin();
  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    display.clearDisplay();
    display.setCursor(5, 25);
    display.println("MPU6050 failed!");
    display.display();
  }
  delay(1000);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(15, 25);
  display.println("System ready...");
  display.display();

}

void Monitoring::showIcon(const char *message) {
  display.clearDisplay();

  display.drawBitmap((SCREEN_WIDTH - 32) / 2, 0, icon_alert, 32, 32, SSD1306_WHITE);

  display.setTextSize(2);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(message, 0, 0, &x1, &y1, &w, &h);

  int xPos = (SCREEN_WIDTH - w) / 2;
  int yPos = 40;
  display.setCursor(xPos, yPos);
  display.println(message);
  display.display();
}

float Monitoring::fallingStatus() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  float accX = ax / 16384.0;
  float accY = ay / 16384.0;
  float accZ = az / 16384.0;
  return sqrt(accX * accX + accY * accY + accZ * accZ);
}