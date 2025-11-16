#include <Arduino.h>
#include <DHT.h>
#include "dht_sensor.h"
// access shared sensor state
#include "state.h"

#define DHTPIN 4
#define DHTTYPE DHT11

static DHT dht(DHTPIN, DHTTYPE);
static const unsigned long sampleInterval = 2000; // ms

void dht_setup() {
  // enable internal pull-up similar to your snippet
  pinMode(DHTPIN, INPUT_PULLUP);
  dht.begin();
}

void dht_loop() {
  static unsigned long lastSample = 0;
  unsigned long now = millis();
  if (now - lastSample < sampleInterval) return;
  lastSample = now;

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // write latest readings to shared state for the dashboard
  if (isnan(humidity) || isnan(temperature)) {
    lastDhtValid = false;
  } else {
    lastTemperatureC = temperature;
    lastHumidityPct = humidity;
    lastDhtValid = true;
  }
}
