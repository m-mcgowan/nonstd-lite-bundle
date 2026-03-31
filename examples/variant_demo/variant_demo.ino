// variant_demo — type-safe union with std::variant on any platform
//
// std::variant is a type-safe alternative to C unions. It knows which
// type it currently holds and prevents accessing the wrong one.
// nonstd-lite-bundle provides it on platforms where the standard header
// is missing.

#include <variant>

// A sensor reading that can be one of several types.
// Much safer than a C union + type tag.
using SensorReading = std::variant<float, int, bool>;

const char* reading_type(const SensorReading& r) {
    if (std::holds_alternative<float>(r)) return "float";
    if (std::holds_alternative<int>(r))   return "int";
    if (std::holds_alternative<bool>(r))  return "bool";
    return "unknown";
}

void print_reading(const SensorReading& r) {
    if (auto* f = std::get_if<float>(&r)) {
        Serial.print(*f, 1);
        Serial.println(" (float)");
    } else if (auto* i = std::get_if<int>(&r)) {
        Serial.print(*i);
        Serial.println(" (int)");
    } else if (auto* b = std::get_if<bool>(&r)) {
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
