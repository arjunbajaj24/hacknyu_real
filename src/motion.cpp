#include <Arduino.h>
#include "state.h"
#include "motion.h"

static const int pirPin = 14;   // PIR sensor pin
static const unsigned long sampleMs = 100; // sampling interval

void motion_setup() {
  pinMode(pirPin, INPUT);
}

void motion_loop() {
  static int lastState = LOW;
  int pirState = digitalRead(pirPin);  // 0 or 1
  if (pirState == HIGH && lastState == LOW) {
    // set shared timestamp for other code to display a short-lived indicator
    lastMotionMillis = millis();
  }
  lastState = pirState;
  delay(sampleMs);  // small debounce
}