#include <Arduino.h>
#include "state.h"
#include "distance.h"

#define TRIG_PIN 26
#define ECHO_PIN 25

// smoothing and in-bed detection parameters
static float smoothedDistance = 0.0f;
// alpha for exponential moving average (0..1) lower => smoother
static const float emaAlpha = 0.25f;
// thresholds (cm) - tune these for your cardboard bed and ultrasonic placement
static const int inBedThreshold = 30;    // below this -> candidate for in-bed
static const int inBedHysteresis = 6;    // hysteresis gap in cm

void distance_setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void distance_loop() {
  // Trigger ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  int distance = 0;
  if (duration > 0) distance = (int)(duration * 0.034 / 2);
  if (distance < 0) distance = 0;

  // initialize smoothedDistance on first reading
  if (smoothedDistance == 0.0f && distance > 0) smoothedDistance = distance;
  // EMA smoothing to reduce jitter
  smoothedDistance = emaAlpha * distance + (1.0f - emaAlpha) * smoothedDistance;

  // Update shared distance (rounded)
  lastDistanceCm = (int)round(smoothedDistance);

  // in-bed detection with simple hysteresis
  int lowTrigger = inBedThreshold - inBedHysteresis;
  int highTrigger = inBedThreshold + inBedHysteresis;

  if (lastInBed) {
    if (lastDistanceCm > highTrigger) lastInBed = false;
  } else {
    if (lastDistanceCm < lowTrigger) lastInBed = true;
  }

  // small delay to avoid burning CPU
  delay(200);
}