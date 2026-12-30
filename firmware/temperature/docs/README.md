# Lab preparation records

No physical calibration or current measurements have been taken in this work package. The two CSV files are intentionally blank and are not software-test results.

| File | Status and intended use |
| --- | --- |
| `calibration_plan.md` | Proposed comparison procedure; confirm setup and acceptance criteria with the supervisor. |
| `calibration_measurements.csv` | Blank lab sheet: enter paired reference/probe readings and sensor-minus-reference error. Conditions A, B and C are placeholders for three approved temperature conditions. |
| `battery_life_plan.md` | Proposed current-measurement procedure and weighted-average/runtime calculation method. |
| `energy_measurements.csv` | Blank lab sheet: enter whole-device current, voltage, mode duration, method and notes. |

## Recording rules

1. Keep measured values blank until collected. A blank is not a zero.
2. Use degrees Celsius, milliamperes, seconds and volts as named in the CSV headers.
3. For calibration, record the reference thermometer, its accuracy, the probe position and the actual temperature condition. Use an unambiguous date/time such as `2027-01-19T10:00:00+01:00`.
4. Calculate calibration error as sensor temperature minus reference temperature. The CSV contains no automatic formulas.
5. The energy-mode labels are starting categories, not an already established duty cycle. Revise them to mutually exclusive whole-device modes before calculating average current. Record an LED-plus-radio combination separately when appropriate.
6. Record repeated current measurements in additional rows with the conditions in notes. Distinguish repeated measurements from separate time segments before calculating a duty-cycle average.
7. Estimate runtime only after measured current and a documented usable battery capacity are available. No runtime is claimed here.

For completed software checks, open [verification.md](verification.md) and [test_evidence](test_evidence/).
