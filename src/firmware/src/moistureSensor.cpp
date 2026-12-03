#include <Arduino.h>
#include <moistureSensor.h>

MoistureSensor::MoistureSensor(int pin, int dryValue, int wetValue)
    : pin(pin), dryValue(dryValue), wetValue(wetValue) {}

int MoistureSensor::toPercent(int sensorValue) const {
    return map(sensorValue, dryValue, wetValue, 0, 100);
}

void MoistureSensor::begin() {
  pinMode(pin, INPUT);
  analogReference(EXTERNAL);
}

int MoistureSensor::readSensor() const {
    int rawSensorValue = analogRead(pin);
    int percentValue = toPercent(rawSensorValue);
    return constrain(percentValue, 0, 100);
}