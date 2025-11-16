#include "state.h"

// Definition of the shared variable tracking last motion time (millis)
volatile uint32_t lastMotionMillis = 0;

// shared sensor values
volatile int lastDistanceCm = 0;
volatile float lastTemperatureC = 0.0f;
volatile float lastHumidityPct = 0.0f;
volatile bool lastDhtValid = false;

// in-bed state (true when a person is detected on the bed)
volatile bool lastInBed = false;

// light sensor state
// light sensor removed
