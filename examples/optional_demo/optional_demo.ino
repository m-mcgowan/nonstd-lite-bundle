// optional_demo — parse-or-fail with nonstd::optional on any platform.
//
// std::optional is C++17. This example uses nonstd::optional via
// <nonstd/optional.hpp>, which works at C++11+ on every platform. At C++17+
// where the toolchain provides std::optional, nonstd::optional is just an
// alias (zero overhead). At earlier standards, it's a drop-in polyfill.

#include <nonstd/optional.hpp>

// Parse a non-negative integer from a null-terminated string.
// Returns nonstd::nullopt on empty input or non-digit characters.
nonstd::optional<int> parse_int(const char* s) {
    if (!s || *s == '\0') return nonstd::nullopt;
    int result = 0;
    while (*s) {
        if (*s < '0' || *s > '9') return nonstd::nullopt;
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
