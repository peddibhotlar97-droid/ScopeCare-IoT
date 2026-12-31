#include <cassert>
#include <iostream>
#include "Arduino.h"
#include "scopecare_types.h"
#include "../src/status_leds.h"
#include "../src/state_machine.h"

int main() {
  setupStatusLeds();
  ScopeCareStateMachine sm;
  using S = scopecare::OperatingState;

  assert(sm.evaluate(false, false, true, false, true, 180, 0) == S::Fault);
  assert(sm.evaluate(false, true, true, false, false, 180, 1000) == S::Fault);

  assert(sm.evaluate(true, true, true, false, true, 180, 2000) == S::InUse);
  sm.updateLeds(S::InUse, 2000);
  assert(fakeDigitalValues()[YELLOW_LED] == LOW);
  assert(fakeDigitalValues()[GREEN_LED] == LOW);
  assert(fakeDigitalValues()[RED_LED] == LOW);

  assert(sm.evaluate(false, true, false, false, true, 180, 3000) == S::Cooling);
  sm.updateLeds(S::Cooling, 3000);
  assert(fakeDigitalValues()[YELLOW_LED] == HIGH);

  assert(sm.evaluate(false, true, true, false, true, 180, 10000) == S::ReadyToCover);
  sm.updateLeds(S::ReadyToCover, 10000);
  assert(fakeDigitalValues()[GREEN_LED] == HIGH);

  assert(sm.evaluate(false, true, true, false, true, 180, 189999) == S::ReadyToCover);
  assert(sm.evaluate(false, true, true, false, true, 180, 190000) == S::Reminder);
  sm.updateLeds(S::Reminder, 190000);
  assert(fakeDigitalValues()[RED_LED] == HIGH);

  assert(sm.evaluate(false, true, true, true, true, 180, 195000) == S::Stored);
  sm.updateLeds(S::Stored, 195000);
  assert(fakeDigitalValues()[RED_LED] == LOW);

  assert(sm.evaluate(false, true, true, false, true, 180, 200000) == S::ReadyToCover);
  assert(sm.evaluate(false, true, true, false, true, 180, 380000) == S::Reminder);

  sm.updateLeds(S::Fault, 0);
  assert(fakeDigitalValues()[RED_LED] == HIGH);
  sm.updateLeds(S::Fault, 500);
  assert(fakeDigitalValues()[RED_LED] == LOW);

  std::cout << "State machine and LED tests passed.\n";
  return 0;
}
