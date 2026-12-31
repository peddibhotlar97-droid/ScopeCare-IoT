# Simulated Test Record (Vishal)

Host tests executed with `g++ -std=c++17 -Wall -Wextra` using `tests/fakes/Arduino.h`.

| Test Case | Input Summary | Expected State / Output | Result |
| :--- | :--- | :--- | :--- |
| ADC init | `ldr.begin()` | 12-bit resolution, GPIO 5 `INPUT` | PASS |
| LDR lit / hold / unlit | 2800 / 2500 / 2300 | ON / ON / OFF | PASS |
| Invalid temp / cover | `false` | `FAULT` | PASS |
| Active microscope | `microscopeOn = true` | `IN_USE`, all LEDs OFF | PASS |
| Cooling | `OFF`, `coolingReady = false` | `COOLING`, Yellow LED ON | PASS |
| Ready before 180 s | `t = 10 s`, `t = 189.999 s` | `READY_TO_COVER`, Green LED ON | PASS |
| Reminder at 180 s | `t = 190.000 s` | `REMINDER`, Red LED ON | PASS |
| Cover replaced | `coverPresent = true` | `STORED`, all LEDs OFF | PASS |
| Timer restart | Cover removed at `t = 200 s` | `READY_TO_COVER` until `t = 380 s` | PASS |
| Fault LED blink | `t = 0 ms` / `t = 500 ms` | Red HIGH / Red LOW | PASS |
