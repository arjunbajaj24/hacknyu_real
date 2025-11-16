#include <Arduino.h>
#include "state.h"

// Dashboard prints all sensor stats on separate lines and updates them in-place.
// It runs in the main loop and refreshes at an interval.

static const unsigned long refreshMs = 500; // update interval for dashboard

void dashboard_setup() {
  // nothing to setup, serial started in main
}

void dashboard_loop() {
  static unsigned long last = 0;
  unsigned long now = millis();
  if (now - last < refreshMs) return;
  last = now;

  // Build a single-line dashboard and overwrite it in-place.
  // Format: Motion | Distance cm | Temp C | Hum %
  char buf[128];
  unsigned long nowMs = millis();
  bool motion = (lastMotionMillis != 0 && nowMs - lastMotionMillis <= 3000);

  // build motion + in-bed status + temp/hum
  const char *inBedStr = lastInBed ? "IN BED" : "OUT";
  if (lastDhtValid) {
    // Show one decimal for temp/hum
    int t = (int)round(lastTemperatureC * 10);
    int h = (int)round(lastHumidityPct * 10);
    // display In-bed status instead of distance; include distance in parentheses for debugging
    snprintf(buf, sizeof(buf), "%s | %s | (Dist:%3dcm) | T: %2d.%1dC | H: %2d.%1d%%",
      motion ? "MOTION" : "no motion",
      inBedStr,
      lastDistanceCm,
      t/10, abs(t%10),
      h/10, abs(h%10));
  } else {
    snprintf(buf, sizeof(buf), "%s | %s | (Dist:%3dcm) | T: --.-C | H: --.-%%",
      motion ? "MOTION" : "no motion",
      inBedStr,
      lastDistanceCm);
  }

  // Ensure we clear any leftover characters from previous longer line by padding with spaces.
  // Keep a fixed output width so the overwrite is clean.
  const int outWidth = 80;
  char out[outWidth + 1];
  int len = snprintf(out, sizeof(out), "\r%-*s", outWidth, buf);
  // Print the line (no newline) so next print with \r overwrites it.
  Serial.print(out);
}
