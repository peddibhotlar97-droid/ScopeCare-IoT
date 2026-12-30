# Temperature module

**Latest result:** All 25 software checks and the Heltec build passed on Neha's Windows laptop. See [Windows verification results](docs/windows_verification.md) for the actual saved logs.

**Owner:** Neha. **Repository folder:** `firmware/temperature/`.

The module reads a DS18B20 on GPIO4 and returns temperature, validity, a temperature-condition flag and a sample timestamp. Vishal's code handles the overall operating state, LEDs and reminders.

## What is complete

- Temperature evaluation and scheduled DS18B20 acquisition are implemented.
- Nine evaluation tests and sixteen sensor-control checks passed using laptop software tests. The checks were rerun from the supplied source files on 30 December 2026; the captured output is in [test evidence](docs/test_evidence/).
- Neha reported a successful build against the real Heltec libraries on her Windows laptop. See the [reported board-build record](docs/heltec_build_record.md).
- Calibration and energy-measurement procedures and blank recording sheets are prepared.

**Pending:** physical sensor verification, calibration, energy measurements, full-system integration and approval of the real cooling criterion. Passing the software tests does not establish safe microscope covering.

## Start here

| Resource | Purpose |
| --- | --- |
| [Verification summary](docs/verification.md) | Results, evidence sources and test limitations |
| [How the simulated tests work](docs/simulated_tests.md) | Laptop test method and a presentation demonstration |
| [Integration instructions](docs/integration.md) | Calls and result fields for Vishal |
| [Lab preparation](docs/README.md) | Why the two measurement sheets are blank |
| [Windows verification command](scripts/verify.ps1) | Rebuild, run and capture tests and optionally the Heltec build |

## Tools and hardware

| Item | Recorded configuration |
| --- | --- |
| Hardware | Heltec WiFi LoRa 32 V3, PCB revision V3.2 |
| Board target | `Heltec-esp32:esp32:heltec_wifi_lora_32_V3` |
| Heltec board package | 3.3.8 |
| Arduino CLI on Neha's laptop | 1.6.0 |
| Sensor libraries | DallasTemperature 4.0.6; OneWire 2.3.8 |
| Laptop test compiler | C++17; Neha used MSYS2 UCRT64 GCC 16.2.0 |

Use three-wire sensor power: VDD to 3V3, GND to GND, DATA to GPIO4. Fit a 4.7 kOhm DATA pull-up to 3V3 unless already fitted, and check the actual probe wire labels before connecting. Physical wiring has not been verified by the software tests.

## Cooling configuration

`temperature.ino` sets the threshold to NaN, keeping `cooling_condition_met` false. The 30 C value in the tests is a software-test example only. A real criterion must be agreed using the microscope instructions and the approved measuring position. Any required cooling time belongs in the overall control logic.

## Reproduce the results on Windows

From this module folder in PowerShell:

```powershell
powershell -NoProfile -File .\scripts\verify.ps1 -IncludeHeltecBuild
```

Review the supplied script before running it. It compiles the tests, runs them, records the tool versions, and compiles the standalone sketch when `-IncludeHeltecBuild` is supplied. It does not upload firmware or contact GitHub. Arduino CLI and its packages must already be installed.

The Windows script is provided for Neha to run; it has not been executed in the assistant Linux environment. The command writes raw output to `docs/test_evidence/windows/`. Expected test totals are 9 passing evaluation cases and 16 passing sensor-control checks, both with zero failures. A board build is a compile check, not a sensor measurement.

For laptop tests only, omit `-IncludeHeltecBuild`. Manual compiler commands are listed in [the test-method document](docs/simulated_tests.md).

Generated executables and board output are excluded by `.gitignore`. Keep the test logs; do not enter simulated values into physical measurement sheets.

