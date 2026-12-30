# Temperature inputs for Vishal

## Files and calls

Copy the four files in `src/` together into the consuming Arduino sketch's `src/` folder. This is possible in Vishal's own project before the other modules are available.

Above the existing `setup()`:

```cpp
#include "src/ds18b20_sensor.h"
#include <limits>

DS18B20Sensor temperatureSensor(
    std::numeric_limits<float>::quiet_NaN()
);
```

Inside the existing `setup()`:

```cpp
temperatureSensor.begin();
```

Inside the existing `loop()`, before the state machine reads its inputs:

```cpp
temperatureSensor.update();
const TemperatureResult temperatureInput = temperatureSensor.latest();
```

Keep one `setup()` and `loop()` in the final sketch. The supplied `temperature.ino` is a standalone example, not a second entry point to add to the combined firmware. Call `update()` frequently and reserve GPIO4 for this sensor module.

## Result fields

| Field | Type | Meaning |
| --- | --- | --- |
| `temperature_c` | `float` | Celsius; use only if `temperature_valid` is true. Invalid results may contain the default zero, which is not a measurement. |
| `temperature_valid` | `bool` | Usability according to the implemented acquisition/age checks. It is not a calibration certificate. |
| `cooling_condition_met` | `bool` | A usable temperature is at or below the supplied finite threshold. False when the threshold is unset. |
| `sample_time_ms` | `std::uint32_t` | Time of result retrieval in milliseconds since startup, including failed attempts. Not a calendar timestamp or exact conversion-start time. |

Require both validity and the temperature-condition flag before applying any other readiness conditions. The consuming state machine also checks microscope OFF and any approved waiting time. It owns LEDs, reminder delay and global states.

## Timing and configuration

- Request interval: 2,000 ms from the preceding conversion request, when `update()` is called regularly.
- Conversion waiting: at least 750 ms at the configured 12-bit resolution; no `delay()` is used to wait for conversion. OneWire transactions and discovery still take execution time.
- Age limit in `latest()`: a result older than 5,000 ms is marked invalid.
- Threshold: constructor parameter. Replace NaN only after the actual criterion is agreed. The current class has no runtime threshold setter.
- Libraries: DallasTemperature 4.0.6 and OneWire 2.3.8; board core 3.3.8.

For a laptop-only state-machine simulation, include `temperature.h`, provide a `TemperatureResult` record and call the state machine with that record. Do not compile the hardware files with a laptop compiler unless using the fake headers. Use either simulated inputs or `latest()` as the source for a given test.

## Physical checks still needed

Verify mounting, accuracy, the actual sampling timing, power-on/reset readings, disconnect/reconnect recovery and interactions with the other modules. The fake library does not establish the real library or device's behaviour. Sensor rediscovery after errors can add processing time; check this during full-system tests.
