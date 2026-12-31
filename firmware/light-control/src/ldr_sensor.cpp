#include "ldr_sensor.h"

LdrSensor::LdrSensor(const LdrConfig& config)
    : config_(config) {}

void LdrSensor::begin() {
  analogReadResolution(12);
  pinMode(LDR_PIN, INPUT);
}

int LdrSensor::readRaw() const {
  return analogRead(LDR_PIN);
}

int LdrSensor::readFiltered() const {
  long total = 0;
  for (int i = 0; i < config_.filterSamples; ++i) {
    total += analogRead(LDR_PIN);
  }
  return static_cast<int>(total / config_.filterSamples);
}

bool LdrSensor::isMicroscopeOn(int adcValue) {
  if (config_.onWhenHigh) {
    if (adcValue >= config_.onThreshold) {
      microscopeOn_ = true;
    } else if (adcValue <= config_.offThreshold) {
      microscopeOn_ = false;
    }
  } else {
    if (adcValue <= config_.offThreshold) {
      microscopeOn_ = true;
    } else if (adcValue >= config_.onThreshold) {
      microscopeOn_ = false;
    }
  }
  return microscopeOn_;
}

void LdrSensor::setThresholds(int onThreshold, int offThreshold) {
  config_.onThreshold = onThreshold;
  config_.offThreshold = offThreshold;
}
