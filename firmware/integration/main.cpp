#include <Arduino.h>
#include <math.h>
#include "ds18b20_sensor.h"
#include "reed_switch.h"
#include "scopecare_types.h"
#include "payload_codec.h"
#include "ldr_sensor.h"
#include "status_leds.h"
#include "state_machine.h"

namespace {
constexpr int kReedPin = 6;
constexpr uint32_t kDebounceMs = 50;
constexpr uint32_t kSampleIntervalMs = 1000;
constexpr uint32_t kUplinkIntervalMs = 60000;

// Keep NAN until supervisor confirms safe-cover temperature
constexpr float kCoolingThresholdC = NAN;

DS18B20Sensor tempSensor(kCoolingThresholdC);
scopecare::ReedSwitchDebouncer reed(kDebounceMs, true);
LdrSensor ldr;
ScopeCareStateMachine stateMachine;
scopecare::DeviceSample sample;

uint32_t lastSampleMs = 0;
uint32_t lastUplinkMs = 0;
} // namespace

void setup() {
  Serial.begin(115200);

  ldr.begin();
  setupStatusLeds();
  allLedsOff();

  pinMode(kReedPin, INPUT_PULLUP);
  sample.reminder_delay_s = 180;
  sample.state = scopecare::OperatingState::Unknown;

  tempSensor.begin();
  Serial.println("ScopeCare Heltec V3 firmware started");
}

void loop() {
  const uint32_t nowMs = millis();

  tempSensor.update();
  const bool coverChanged = reed.update(digitalRead(kReedPin) == HIGH, nowMs);

  if (coverChanged || (nowMs - lastSampleMs) >= kSampleIntervalMs) {
    lastSampleMs = nowMs;

    const TemperatureResult temp = tempSensor.latest();
    const int ldrValue = ldr.readFiltered();
    const bool scopeOn = ldr.isMicroscopeOn(ldrValue);

    sample.temperature_c = temp.temperature_c;
    sample.temperature_valid = temp.temperature_valid;
    sample.cover_present = reed.cover_present();
    sample.cover_valid = reed.valid();

    const scopecare::OperatingState prevState = sample.state;
    sample.state = stateMachine.evaluate(
        scopeOn,
        temp.temperature_valid,
        temp.cooling_condition_met,
        sample.cover_present,
        sample.cover_valid,
        sample.reminder_delay_s,
        nowMs);

    Serial.printf("State: %s | LDR: %d (%s) | Temp: %.2f C (val:%d cool:%d) | Cover: %d (val:%d)\n",
                  ScopeCareStateMachine::stateName(sample.state),
                  ldrValue,
                  scopeOn ? "ON" : "OFF",
                  sample.temperature_c,
                  sample.temperature_valid,
                  temp.cooling_condition_met,
                  sample.cover_present,
                  sample.cover_valid);

    if (coverChanged || sample.state != prevState || (nowMs - lastUplinkMs) >= kUplinkIntervalMs) {
      lastUplinkMs = nowMs;
      sample.sequence++;
      const auto payload = scopecare::encode_uplink(sample);
      Serial.print("Uplink:");
      for (uint8_t b : payload) {
        Serial.printf(" %02X", b);
      }
      Serial.println();
      // LoRaWAN Class A TX/RX hook goes here in lab
    }
  }

  stateMachine.updateLeds(sample.state, nowMs);
}
