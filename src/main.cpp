#include <Arduino.h>

#include "dashboard.h"
#include "distance.h"
#include "motion.h"
#include "dht_sensor.h"

void setup() {
  Serial.begin(115200);
  // initialize modules
  motion_setup();
  distance_setup();
  dht_setup();
  dashboard_setup();
}

void loop() {
  motion_loop();
  distance_loop();
  dht_loop();
  dashboard_loop();
}
