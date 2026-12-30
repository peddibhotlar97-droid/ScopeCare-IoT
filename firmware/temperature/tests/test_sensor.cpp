#include "../src/ds18b20_sensor.h"
#include <Arduino.h>
#include <iostream>

int failures = 0;
int checks = 0;

void check(bool condition, const char* name) {
    ++checks;
    std::cout << (condition ? "PASS: " : "FAIL: ") << name << "\n";
    if (!condition) {
        ++failures;
    }
}

int main() {
    Fake::reset();
    DS18B20Sensor sensor(30.0f);
    sensor.begin();

    check(!sensor.latest().temperature_valid,
          "Startup result is invalid");
    check(!Fake::waits_for_conversion,
          "Conversion waiting is asynchronous");
    check(Fake::requests == 1,
          "Startup requests one conversion");

    Fake::now = 749;
    sensor.update();
    check(!sensor.latest().temperature_valid,
          "No reading before 750 milliseconds");

    Fake::now = 750;
    sensor.update();
    check(sensor.latest().temperature_valid &&
          sensor.latest().cooling_condition_met &&
          sensor.latest().sample_time_ms == 750,
          "Completed conversion produces a valid result");

    Fake::now = 1999;
    sensor.update();
    check(Fake::requests == 1,
          "No early conversion request");

    Fake::now = 2000;
    sensor.update();
    check(Fake::requests == 2,
          "Next conversion requested at two seconds");

    Fake::connected = false;
    Fake::now = 2750;
    sensor.update();
    check(!sensor.latest().temperature_valid &&
          !sensor.latest().cooling_condition_met,
          "Disconnection invalidates the result");

    Fake::connected = true;
    Fake::now = 4000;
    sensor.update();
    Fake::now = 4750;
    sensor.update();
    Fake::now = 6000;
    sensor.update();
    Fake::now = 6750;
    sensor.update();
    check(sensor.latest().temperature_valid,
          "Sensor is rediscovered after reconnection");

    Fake::now = 11750;
    check(sensor.latest().temperature_valid,
          "Reading remains valid at the five-second age boundary");

    Fake::now = 11751;
    check(!sensor.latest().temperature_valid &&
          !sensor.latest().cooling_condition_met,
          "Older reading is invalidated");

    Fake::reset();
    Fake::connected = false;
    DS18B20Sensor absentAtStartup(30.0f);
    absentAtStartup.begin();
    Fake::now = 750;
    absentAtStartup.update();
    check(!absentAtStartup.latest().temperature_valid,
          "Missing sensor at startup stays invalid");

    Fake::connected = true;
    Fake::now = 2000;
    absentAtStartup.update();
    Fake::now = 2750;
    absentAtStartup.update();
    Fake::now = 4000;
    absentAtStartup.update();
    Fake::now = 4750;
    absentAtStartup.update();
    check(absentAtStartup.latest().temperature_valid,
          "Sensor connected after startup is discovered");

    Fake::reset();
    DS18B20Sensor unfinished(30.0f);
    unfinished.begin();
    Fake::conversion_complete = false;
    Fake::now = 750;
    unfinished.update();
    check(!unfinished.latest().temperature_valid,
          "Incomplete conversion is rejected");

    Fake::reset();
    DS18B20Sensor outOfRange(30.0f);
    outOfRange.begin();
    Fake::reading = 126.0f;
    Fake::now = 750;
    outOfRange.update();
    check(!outOfRange.latest().temperature_valid,
          "Out-of-range sensor value is rejected");

    Fake::reset();
    Fake::now = 0xFFFFFF00U;
    DS18B20Sensor rollover(30.0f);
    rollover.begin();
    Fake::now = 494;
    rollover.update();
    check(rollover.latest().temperature_valid,
          "Conversion timing survives clock rollover");

    std::cout << "Checks: " << checks
              << " | Failures: " << failures << "\n";

    return failures == 0 ? 0 : 1;
}
