# Verification summary

## Evidence and status

| Check | Result | Evidence source |
| --- | --- | --- |
| Temperature evaluation | 9 cases passed, exit code 0 | [Captured laptop-program rerun](test_evidence/assistant_linux_20261230/evaluation_run.txt), executed in the assistant Linux environment on 30 December 2026 |
| Sensor-control logic with fake libraries | 16 checks passed, exit code 0 | [Captured fake-sensor rerun](test_evidence/assistant_linux_20261230/sensor_run.txt), same environment |
| Heltec board compilation | Success reported by Neha | [Transcribed Windows build record](heltec_build_record.md); not independently rebuilt in the assistant environment |
| Physical sensor accuracy and fault recovery | Pending | No hardware measurements supplied |
| Cooling criterion | Pending approval | Standalone sketch uses an unset threshold |
| Current and battery life | Pending measurements | Blank sheets and calculation procedure only |

Raw rerun evidence includes compiler version, compilation output, exit codes, environment metadata and original-byte and LF-normalized hashes of the source/test files. Git line-ending conversion may change the original-byte hashes. Open [the evidence directory](test_evidence/assistant_linux_20261230/). A dated Windows evidence folder can be produced with the verification script; it must only be described as completed after that command runs successfully.

## Nine evaluation cases

The example finite threshold is 30 C. It is not a microscope-covering recommendation.

| Input | Read flag | Threshold | Expected validity | Expected temperature condition |
| --- | --- | --- | --- | --- |
| 35.5 C | true | 30 C | true | false |
| 25 C | true | 30 C | true | true |
| 30 C | true | 30 C | true | true |
| 25 C | false | 30 C | false | false |
| NaN | true | 30 C | false | false |
| Positive infinity | true | 30 C | false | false |
| 25 C | true | NaN | true | false |
| 25 C | true | Positive infinity | true | false |
| 25 C | true | Negative infinity | true | false |

## Sixteen sensor-control checks

1. Initial result is invalid.
2. The asynchronous-conversion option is selected in the fake library.
3. Startup requests one conversion.
4. No reading is accepted at 749 ms.
5. A completed conversion is accepted at 750 ms with its timestamp.
6. No second request is made at 1,999 ms.
7. A second request is made at 2,000 ms.
8. A simulated disconnection invalidates the result.
9. Rediscovery permits recovery after simulated reconnection.
10. A cached result is still valid at the 5,000 ms age boundary.
11. A cached result is invalid at an age of 5,001 ms.
12. A missing sensor at startup remains invalid.
13. A sensor added after startup can be discovered under the fake model.
14. An incomplete conversion is rejected.
15. An out-of-range value of 126 C is rejected.
16. Conversion timing handles a simulated 32-bit clock wrap.

## Interpretation

These are software tests, not measurements from a Heltec or DS18B20. The fake library is a small controlled substitute, not an emulator or independent implementation of the complete DallasTemperature library. The suite does not establish real CRC handling, probe accuracy, latency, electrical faults, power-reset behaviour or safe covering. Those remain physical/integration checks.

The completed code and software checks are progress evidence. The blank calibration and current sheets are lab preparation, not experimental results. File timestamps, later uploads and newly captured logs should not be described as a historical record of continuous earlier Git activity.
