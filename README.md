# ScopeCare IoT

**Smart Microscope Protection and Monitoring System**  
Team 8 — THM — Winter Semester 2026/27  
Interdisciplinary Project on IoT and other Engineering Applications

ScopeCare is a prototype that monitors a microscope's operating state, external temperature and protective-cover position. The intended system provides local status indications and a reminder when the cooling condition is met but the cover has not been replaced.

Device information is intended to reach a dashboard through LoRaWAN, The Things Network (TTN) and MQTT.

**Project supervisors:** Prof. Dr.-Ing. Fabian Mink and Mr. Arsalan Shami.

## Current Progress

Individual software modules, laptop tests, circuit diagrams and an enclosure CAD draft are available. Full-system integration and physical verification remain pending.

| Area | Available Work | Pending Work |
| --- | --- | --- |
| Temperature | DS18B20 acquisition and evaluation, 25 passing software checks, successful Heltec compilation, circuit diagram and measurement plans | Physical sensor testing, calibration, energy measurements and approval of the cooling criterion |
| Cover and communication | Reed-switch acquisition and debounce logic, payload encoding, TTN formatters, laptop tests and circuit documentation | Physical switch testing, TTN join and live uplink/downlink verification |
| Light and control | Vishal reported that his files are ready; upload is pending due to GitHub access issues | Upload, code review, testing and integration |
| Dashboard | Application, simulated messages, software tests and dashboard preview | Verification with live TTN messages and device-confirmed settings |
| Enclosure | Concept drawings, CAD generation script and base/lid STL files | Confirmed component measurements, sensor holders, printing and fit testing |

Software tests use controlled inputs and software substitutes. They do not simulate the electrical hardware or verify physical sensor accuracy. A successful firmware compilation confirms build compatibility, not correct device operation.

## Team and Responsibilities

| Member | Responsibility | Assigned Folders |
| --- | --- | --- |
| Rahul Peddibhotla — Team Leader | Cover detection, LoRaWAN/TTN, coordination and submissions | `firmware/cover-radio/`, `ttn/` |
| Neha Parepalli | Temperature acquisition and evaluation, calibration and energy analysis | `firmware/temperature/` |
| Veera Vishal Reddy Nukalagudem | Light detection, state machine, reminder timing, LEDs and firmware integration | `firmware/light-control/`, `firmware/integration/` — uploads pending |
| Girish Bhatheja | MQTT dashboard, enclosure CAD and mechanical integration | `dashboard/`, `enclosure/` |

## Software, Diagrams and Results

| Resource | Contents |
| --- | --- |
| [Temperature module](firmware/temperature/README.md) | Build instructions, module interface and current status |
| [Temperature verification](firmware/temperature/docs/windows_verification.md) | Saved Windows test and Heltec compilation evidence |
| [Software test method](firmware/temperature/docs/simulated_tests.md) | Explanation of laptop tests and their limitations |
| [Temperature circuit](firmware/temperature/docs/wiring/README.md) | Circuit diagram, connections and datasheet references |
| [Cover and radio module](firmware/cover-radio/README.md) | Source files, tests and module instructions |
| [Cover circuit](firmware/cover-radio/docs/cover-circuit.png) | Cover-switch wiring diagram |
| [TTN formatters](ttn/) | Uplink decoding and downlink encoding |
| [Dashboard](dashboard/README.md) | Setup instructions, simulated-data mode and proposed message fields |
| [Sample messages](docs/sample-data/) | Example uplinks and reminder-delay command |
| [Enclosure](enclosure/README.md) | Concept, CAD previews and outstanding fit checks |
| [Calibration and energy plans](firmware/temperature/docs/README.md) | Planned lab procedures and measurement worksheets |

Follow each module's README to build or run it. The standalone firmware examples demonstrate individual modules; they are not yet a combined device application.

## Hardware

The planned prototype uses:

- Heltec WiFi LoRa 32 V3, PCB revision V3.2.
- DS18B20 temperature probe.
- MC-38A reed switch and magnet.
- LDR light sensor.
- Status LEDs with individual series resistors.
- Battery supply and enclosure.

The temperature module uses **GPIO4**. The cover module uses **GPIO6** with an input pull-up. The complete pin allocation, component leads and power connections should be verified before assembly.

## Cooling Configuration

The cooling criterion and probe position require agreement with the supervisors and the microscope's operating instructions.

The temperature example leaves the threshold unset, keeping cooling readiness disabled. Values used in software tests are examples, not approved operating limits.

## Collaboration

- Develop changes in the assigned module folders.
- Create a branch from the latest `main`.
- Test changes and submit a pull request describing the work and its verification.
- Rahul coordinates review and merging.
- Vishal coordinates the combined firmware.
- Each module owner maintains their source files, tests and supporting results.

Meeting minutes, the Gantt chart and administrative project documents are maintained in the shared Hessenbox project folder. This repository stores the software and technical results.

## Next Steps

1. Upload and review the remaining light and control module.
2. Confirm shared interfaces and message fields.
3. Build and test the combined firmware.
4. Assemble and verify the hardware in the lab.
5. Record calibration, current measurements and fault-recovery results.
6. Verify live TTN/dashboard communication and enclosure fit.
