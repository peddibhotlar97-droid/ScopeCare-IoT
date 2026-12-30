# Cover inputs for Vishal, message fields for Girish

Above `setup()`:
```cpp
#include "src/reed_sensor.h"
ReedSensor reedSensor;
```
In `setup()`: `reedSensor.begin();`
In `loop()`, before the state machine:
```cpp
reedSensor.update();
const CoverResult coverInput = reedSensor.latest();
```
Fields: `cover_present` (use only if `cover_valid`), `cover_valid`, `sample_time_ms`.
Reserve GPIO6 for this module. One `setup()`/`loop()` in the combined sketch;
`cover_radio.ino` is only a standalone example.

Uplink fields (same names as sample-data): `temperature_c`, `temperature_valid`,
`cover_present`, `cover_valid`, `state`, `reminder_delay_s`. TTN fPort 1,
formatters in `ttn/`. Downlink: `set_reminder_delay_s`, 30-3600 s, default 180.
Class A: downlink arrives after an uplink, so dashboard requested/confirmed differ.
