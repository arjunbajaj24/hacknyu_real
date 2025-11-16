// Shared runtime state for sensors
#ifndef STATE_H
#define STATE_H

#include <stdint.h>

// Timestamp (millis) of last motion event. 0 if none yet.
extern volatile uint32_t lastMotionMillis;

// Last measured distance in cm (0 if unknown)
extern volatile int lastDistanceCm;

// True when distance sensor indicates a person/object is on the bed (in-bed)
extern volatile bool lastInBed;

// Last DHT readings. If the reading was invalid, lastDhtValid=false.
extern volatile float lastTemperatureC;
extern volatile float lastHumidityPct;
extern volatile bool lastDhtValid;

// Light sensor removed

#endif // STATE_H
