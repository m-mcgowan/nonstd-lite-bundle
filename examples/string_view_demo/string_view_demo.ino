// string_view_demo — use std::string_view on any platform
//
// std::string_view is a lightweight, non-owning reference to a string.
// It avoids copying and allocation — ideal for embedded systems where
// memory is constrained. nonstd-lite-bundle provides it on platforms
// where the standard library header is missing.

#include <string_view>

// Check if a string starts with a given prefix — no allocation, no copies.
bool starts_with(std::string_view str, std::string_view prefix) {
    return str.size() >= prefix.size()
        && str.substr(0, prefix.size()) == prefix;
}

// Extract a key from "key=value" format.
std::string_view extract_key(std::string_view pair) {
    auto pos = pair.find('=');
    if (pos == std::string_view::npos) return pair;
    return pair.substr(0, pos);
}

// Extract a value from "key=value" format.
std::string_view extract_value(std::string_view pair) {
    auto pos = pair.find('=');
    if (pos == std::string_view::npos) return {};
    return pair.substr(pos + 1);
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 5000) delay(10);

    Serial.println("[nonstd-lite] string_view_demo");

    // string_view from string literal — zero allocation
    std::string_view greeting = "Hello, embedded world!";
    Serial.print("Length: ");
    Serial.println(static_cast<int>(greeting.size()));

    // Prefix check
    if (starts_with(greeting, "Hello")) {
        Serial.println("Starts with 'Hello' ✓");
    }

    // Key-value parsing without any heap allocation
    std::string_view config = "sensor_interval=5000";
    auto key = extract_key(config);
    auto val = extract_value(config);

    // Print using data()/size() since Arduino doesn't know string_view
    Serial.print("Key: ");
    for (size_t i = 0; i < key.size(); ++i) Serial.print(key[i]);
    Serial.print(" = ");
    for (size_t i = 0; i < val.size(); ++i) Serial.print(val[i]);
    Serial.println();
}

void loop() {}
