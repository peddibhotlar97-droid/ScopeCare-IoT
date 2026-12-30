#include "../src/temperature.h"
#include <iostream>
#include <limits>

int main() {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float infinity = std::numeric_limits<float>::infinity();

    struct TestCase {
        const char* name;
        float temperature;
        bool sensor_ok;
        float threshold;
        bool expected_valid;
        bool expected_cooling;
    };

    const TestCase cases[] = {
        {"Above threshold", 35.5f, true, 30.0f, true, false},
        {"Below threshold", 25.0f, true, 30.0f, true, true},
        {"At threshold", 30.0f, true, 30.0f, true, true},
        {"Failed reading", 25.0f, false, 30.0f, false, false},
        {"NaN reading", nan, true, 30.0f, false, false},
        {"Infinite reading", infinity, true, 30.0f, false, false},
        {"NaN threshold", 25.0f, true, nan, true, false},
        {"Positive infinite threshold", 25.0f, true, infinity, true, false},
        {"Negative infinite threshold", 25.0f, true, -infinity, true, false}
    };

    int failures = 0;

    for (const auto& test : cases) {
        const auto result = evaluateTemperature(
            test.temperature, test.sensor_ok, 12000, test.threshold
        );

        const bool passed =
            result.temperature_valid == test.expected_valid &&
            result.cooling_condition_met == test.expected_cooling &&
            result.sample_time_ms == 12000 &&
            (!test.expected_valid ||
             result.temperature_c == test.temperature);

        std::cout << (passed ? "PASS: " : "FAIL: ")
                  << test.name << "\n";

        if (!passed) {
            ++failures;
        }
    }

    std::cout << "Failures: " << failures << "\n";
    return failures == 0 ? 0 : 1;
}
