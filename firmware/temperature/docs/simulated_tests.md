# How the simulated software tests work

These tests run compiled C++ programs on a laptop. They do not execute on a virtual Heltec board and do not simulate voltage, current, radio signals or the physical temperature probe.

## Evaluation tests

`tests/test_temperature.cpp` calls the actual `evaluateTemperature()` function with chosen inputs. The expected flags are specified in the test. Each case checks validity, the cooling flag, timestamp preservation and temperature preservation for valid readings.

For example, 25 C against the example 30 C threshold must return valid=true and cooling=true. A failed read or NaN temperature must return both flags false. The chosen values are test inputs, not recorded microscope temperatures.

## Sensor-control tests

`tests/test_sensor.cpp` compiles the actual `ds18b20_sensor.cpp` against three small substitutes in `tests/fakes/`:

| Substitute | Controlled behaviour |
| --- | --- |
| `Arduino.h` | `millis()` returns a test-controlled 32-bit clock. |
| `OneWire.h` | Allows construction without an electrical bus. |
| `DallasTemperature.h` | Supplies connection status, a chosen reading and conversion-completion status; counts conversion requests. |

The compiler option `-I tests/fakes` selects those test headers. They are never added to the Heltec include path. In the board build the installed real libraries are used.

The test advances the software clock to 749 ms and checks that no reading is accepted, then to 750 ms and checks the result. It later marks the fake sensor disconnected, checks invalidation and exercises rediscovery after reconnection. These scenarios test the module's decisions under the substitute's assumptions; they do not prove physical recovery.

The test that checks `setWaitForConversion(false)` verifies the option was selected. It does not measure real CPU latency. The fake `setResolution()` is a no-op, so the suite does not verify physical sensor resolution or conversion time.

## Demonstration for the interim presentation

1. Show `temperature.cpp` and its result fields.
2. Show the nine input/expected-output cases in `test_temperature.cpp`.
3. Show the fake clock and connection flag in `tests/fakes/Arduino.h`.
4. Show the 749/750 ms checks in `test_sensor.cpp`.
5. Run the tests and explain one PASS line from each suite.
6. Compile the board sketch with real libraries, if the tools are installed.
7. State that physical readings, calibration and electrical tests remain for the lab.

## Manual commands

Run from `firmware/temperature/` with a C++17 compiler available:

```text
g++ -std=c++17 -Wall -Wextra src/temperature.cpp tests/test_temperature.cpp -o build/native/test_temperature.exe
g++ -std=c++17 -Wall -Wextra -I tests/fakes src/temperature.cpp src/ds18b20_sensor.cpp tests/test_sensor.cpp -o build/native/test_sensor.exe
```

Create `build/native` before using the manual commands. On Windows run the two executables with `& .\build\native\test_temperature.exe` and `& .\build\native\test_sensor.exe` in PowerShell. The verification script creates the folder and captures both outputs automatically.

## Limits

The tests do not establish temperature accuracy, CRC behaviour in the real Dallas library, safe covering, battery life, LoRaWAN performance or successful complete-system integration. A successful board compile establishes toolchain compatibility, not correct hardware operation.
