// optional_demo — use std::optional on any platform, even AVR
//
// nonstd-lite-bundle provides std::optional on platforms where the
// standard library header is missing. On platforms that already have it
// (ESP32, modern STM32), this is zero overhead — the polyfill defers
// to the real implementation.
//
// This example parses a simple integer from a string, returning an
// optional to indicate success or failure.

#include <optional>

// Parse a non-negative integer from a null-terminated string.
// Returns std::nullopt on empty input or non-digit characters.
std::optional<int> parse_int(const char* s) {
    if (!s || *s == '\0') return std::nullopt;
    int result = 0;
    while (*s) {
        if (*s < '0' || *s > '9') return std::nullopt;
        result = result * 10 + (*s - '0');
        ++s;
    }
    return result;
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 5000) delay(10);

    Serial.println("[nonstd-lite] optional_demo");

    // Successful parse
    auto value = parse_int("42");
    if (value.has_value()) {
        Serial.print("Parsed: ");
        Serial.println(value.value());
    }

    // Failed parse
    auto bad = parse_int("hello");
    if (!bad) {
        Serial.println("Parse failed (expected)");
    }

    // value_or with a default
    auto result = parse_int("").value_or(-1);
    Serial.print("Empty string -> ");
    Serial.println(result);  // prints -1
}

void loop() {}
