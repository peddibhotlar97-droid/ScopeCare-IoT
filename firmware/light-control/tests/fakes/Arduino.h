#pragma once
#include <cstdint>
#include <map>

constexpr int INPUT = 0;
constexpr int OUTPUT = 1;
constexpr int INPUT_PULLUP = 2;
constexpr int LOW = 0;
constexpr int HIGH = 1;

inline std::map<int, int>& fakePinModes() {
  static std::map<int, int> m;
  return m;
}

inline std::map<int, int>& fakeDigitalValues() {
  static std::map<int, int> m;
  return m;
}

inline int& fakeAnalogValue() {
  static int v = 0;
  return v;
}

inline int& fakeAdcResolution() {
  static int r = 12;
  return r;
}

inline void pinMode(int pin, int mode) {
  fakePinModes()[pin] = mode;
}

inline void digitalWrite(int pin, int val) {
  fakeDigitalValues()[pin] = val;
}

inline int digitalRead(int pin) {
  return fakeDigitalValues()[pin];
}

inline void analogReadResolution(int bits) {
  fakeAdcResolution() = bits;
}

inline int analogRead(int) {
  return fakeAnalogValue();
}
