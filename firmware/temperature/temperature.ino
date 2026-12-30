#include "src/ds18b20_sensor.h"
#include <limits>

// Cooling decisions remain disabled until an approved threshold is set.
const float COOLING_THRESHOLD_C =
    std::numeric_limits<float>::quiet_NaN();

DS18B20Sensor temperatureSensor(COOLING_THRESHOLD_C);

void setup() {
    Serial.begin(115200);
    temperatureSensor.begin();
}

void loop() {
    temperatureSensor.update();

    static std::uint32_t last_print_ms = 0;
    const std::uint32_t now = millis();

    if (now - last_print_ms >= 2000U) {
        last_print_ms = now;
        const TemperatureResult result = temperatureSensor.latest();

        Serial.print("Temperature: ");
        if (result.temperature_valid) {
            Serial.print(result.temperature_c);
            Serial.print(" C");
        } else {
            Serial.print("INVALID");
        }

        Serial.print(" | Valid: ");
        Serial.print(result.temperature_valid ? "true" : "false");

        Serial.print(" | Cooling condition met: ");
        Serial.print(result.cooling_condition_met ? "true" : "false");

        Serial.print(" | Sample time: ");
        Serial.println(result.sample_time_ms);
    }
}
