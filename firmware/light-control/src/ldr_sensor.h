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
  explicit LdrSensor(const LdrConfig& config = LdrConfig());

  void begin();
  int readRaw() const;
  int readFiltered() const;
  bool isMicroscopeOn(int adcValue);
  void setThresholds(int onThreshold, int offThreshold);

private:
  LdrConfig config_;
  bool microscopeOn_ = false;
};
