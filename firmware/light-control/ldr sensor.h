#pragma once
#include <Arduino.h>

#define LDR_PIN 5

struct LdrConfig {
  int onThreshold = 2600;   // Update after Lab 1 calibration
  int offThreshold = 2400;  // Lower hysteresis bound
  bool onWhenHigh = true;   // Set false if lit indicator drops ADC value
  int filterSamples = 8;
};

class LdrSensor {
public:
  explicit LdrSensor(const LdrConfig& config = LdrConfig())
      : config_(config) {}

  void begin() {
    analogReadResolution(12);  // ESP32-S3 12-bit ADC (0-4095)
    pinMode(LDR_PIN, INPUT);
  }

  int readRaw() const {
    return analogRead(LDR_PIN);
  }

  int readFiltered() const {
    long total = 0;
    for (int i = 0; i < config_.filterSamples; ++i) {
      total += analogRead(LDR_PIN);
    }
    return static_cast<int>(total / config_.filterSamples);
  }

  bool isMicroscopeOn(int adcValue) {
    if (config_.onWhenHigh) {
      if (adcValue >= config_.onThreshold) microscopeOn_ = true;
      else if (adcValue <= config_.offThreshold) microscopeOn_ = false;
    } else {
      if (adcValue <= config_.offThreshold) microscopeOn_ = true;
      else if (adcValue >= config_.onThreshold) microscopeOn_ = false;
    }
    return microscopeOn_;
  }

  void setThresholds(int onThreshold, int offThreshold) {
    config_.onThreshold = onThreshold;
    config_.offThreshold = offThreshold;
  }

private:
  LdrConfig config_;
  bool microscopeOn_ = false;
};
