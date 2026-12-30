#include "reed_sensor.h"

void ReedSensor::begin() {
    pinMode(REED_PIN, INPUT_PULLUP);
}

void ReedSensor::update() {
    debouncer_.update(digitalRead(REED_PIN) == HIGH, millis());
}

CoverResult ReedSensor::latest() const {
    return debouncer_.latest();
}
