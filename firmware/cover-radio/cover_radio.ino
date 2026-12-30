#include "src/reed_sensor.h"
#include "src/payload.h"

// Standalone example. LoRaWAN/TTN sending is added in the lab;
// keys must not be committed to GitHub.
ReedSensor reedSensor;

void setup() {
    Serial.begin(115200);
    reedSensor.begin();
}

void loop() {
    reedSensor.update();
    static std::uint32_t last_print_ms = 0;
    const std::uint32_t now = millis();
    if (now - last_print_ms >= 2000U) {
        last_print_ms = now;
        const CoverResult r = reedSensor.latest();
        Serial.print("Cover present: ");
        Serial.print(r.cover_present ? "true" : "false");
        Serial.print(" | Valid: ");
        Serial.println(r.cover_valid ? "true" : "false");
    }
}
