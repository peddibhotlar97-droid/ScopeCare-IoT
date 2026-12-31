#include <cassert>
#include <iostream>
#include "Arduino.h"
#include "../src/ldr_sensor.h"

int main() {
  LdrSensor ldr;
  ldr.begin();
  assert(fakeAdcResolution() == 12);
  assert(fakePinModes()[LDR_PIN] == INPUT);

  fakeAnalogValue() = 2800;
  assert(ldr.isMicroscopeOn(ldr.readFiltered()) == true);

  fakeAnalogValue() = 2500;
  assert(ldr.isMicroscopeOn(ldr.readFiltered()) == true);

  fakeAnalogValue() = 2300;
  assert(ldr.isMicroscopeOn(ldr.readFiltered()) == false);

  std::cout << "LDR tests passed.\n";
  return 0;
}
