#include "Monitoring.h"
//#include "configFirebase.h"

#include <Arduino.h>

Monitoring monitor;
//ConfigFirebase config;

// Buttons
#define RED_BUTTON    7   // Emergency
#define BLUE_BUTTON   6   // Food/Water
#define GREEN_BUTTON  5   // Medicine/Maintenance
#define BUZZER 2 // EMERGENCY BUZZER

// Threshold for fall detection
const float FALL_THRESHOLD = 2.0;

void setup() {
  Serial.begin(115200);
  monitor.initDisplay();
  monitor.initMPU();
  delay(1000);
  //config.initFirebase();

  pinMode(RED_BUTTON, INPUT_PULLUP);
  pinMode(BLUE_BUTTON, INPUT_PULLUP);
  pinMode(GREEN_BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  if (monitor.fallingStatus() > FALL_THRESHOLD) {
    monitor.showIcon("FALL!");
    //config.sendDataFirebase("FALL");
    tone (BUZZER, 1000, 100);
    delay (150);
    tone (BUZZER, 1250, 100);
  } else if (digitalRead(RED_BUTTON) == LOW) {
    monitor.showIcon("HELP!");
    //config.sendDataFirebase("HELP");
  } else if (digitalRead(BLUE_BUTTON) == LOW) {
    monitor.showIcon("FOOD");
    //config.sendDataFirebase("FOOD");
  } else if (digitalRead(GREEN_BUTTON) == LOW) {
    monitor.showIcon("MEDS");
    //config.sendDataFirebase("MEDS");
  } else {
    monitor.showIcon("OK");
  }

  delay(300);
}
