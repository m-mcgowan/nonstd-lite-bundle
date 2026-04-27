// string_view_demo — zero-allocation string operations with nonstd::string_view.
//
// std::string_view is C++17. This example uses nonstd::string_view via
// <nonstd/string_view.hpp>, which works at C++11+ on every platform. At
// C++17+ where the toolchain provides std::string_view, nonstd::string_view
// is just an alias (zero overhead). At earlier standards, it's a drop-in
// polyfill.

#include <nonstd/string_view.hpp>

// Check if a string starts with a given prefix — no allocation, no copies.
bool starts_with(nonstd::string_view str, nonstd::string_view prefix) {
    return str.size() >= prefix.size()
        && str.substr(0, prefix.size()) == prefix;
}

// Extract a key from "key=value" format.
nonstd::string_view extract_key(nonstd::string_view pair) {
    auto pos = pair.find('=');
    if (pos == nonstd::string_view::npos) return pair;
    return pair.substr(0, pos);
}

// Extract a value from "key=value" format.
nonstd::string_view extract_value(nonstd::string_view pair) {
    auto pos = pair.find('=');
    if (pos == nonstd::string_view::npos) return {};
    return pair.substr(pos + 1);
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 5000) delay(10);

    Serial.println("[nonstd-lite] string_view_demo");

    // string_view from string literal — zero allocation
    nonstd::string_view greeting = "Hello, embedded world!";
    Serial.print("Length: ");
    Serial.println(static_cast<int>(greeting.size()));

    // Prefix check
    if (starts_with(greeting, "Hello")) {
        Serial.println("Starts with 'Hello'");
    }

    // Key-value parsing without any heap allocation
    nonstd::string_view config = "sensor_interval=5000";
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
