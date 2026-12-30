#pragma once
#include <cstdint>
inline std::uint32_t& fakeMillis() { static std::uint32_t v = 0; return v; }
inline std::uint32_t millis() { return fakeMillis(); }
inline int& fakePinLevel() { static int v = 1; return v; }
inline void pinMode(int, int) {}
inline int digitalRead(int) { return fakePinLevel(); }
constexpr int INPUT_PULLUP = 2;
constexpr int HIGH = 1;
constexpr int LOW = 0;
