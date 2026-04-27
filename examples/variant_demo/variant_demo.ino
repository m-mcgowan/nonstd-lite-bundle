// variant_demo — type-safe sensor readings with nonstd::variant.
//
// std::variant is C++17. This example uses nonstd::variant via
// <nonstd/variant.hpp>, which works at C++11+ on every platform. At C++17+
// where the toolchain provides std::variant, nonstd::variant is just an
// alias (zero overhead). At earlier standards, it's a drop-in polyfill.

#include <nonstd/variant.hpp>

// A sensor reading that can be one of several types.
// Much safer than a C union + type tag.
using SensorReading = nonstd::variant<float, int, bool>;

const char* reading_type(const SensorReading& r) {
    if (nonstd::holds_alternative<float>(r)) return "float";
    if (nonstd::holds_alternative<int>(r))   return "int";
    if (nonstd::holds_alternative<bool>(r))  return "bool";
    return "unknown";
}

void print_reading(const SensorReading& r) {
    if (auto* f = nonstd::get_if<float>(&r)) {
        Serial.print(*f, 1);
        Serial.println(" (float)");
    } else if (auto* i = nonstd::get_if<int>(&r)) {
        Serial.print(*i);
        Serial.println(" (int)");
    } else if (auto* b = nonstd::get_if<bool>(&r)) {
        Serial.println(*b ? "true (bool)" : "false (bool)");
    }
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 5000) delay(10);

    Serial.println("[nonstd-lite] variant_demo");

    // Create readings of different types
    SensorReading temperature = 23.5f;
    SensorReading error_count = 42;
    SensorReading alert = true;

    // Type-safe access
    Serial.print("Temperature: ");
    print_reading(temperature);

    Serial.print("Errors: ");
    print_reading(error_count);

    Serial.print("Alert: ");
    print_reading(alert);

    // Index-based access
    Serial.print("Variant index: ");
    Serial.println(static_cast<int>(temperature.index()));
}

void loop() {}
