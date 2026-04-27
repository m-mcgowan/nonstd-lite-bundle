// span_demo — safe array views with nonstd::span on any platform.
//
// std::span is a C++20 feature. This example uses nonstd::span via
// <nonstd/span.hpp>, which works at C++11 and later on every platform.
// At C++20+ where the toolchain supports it, nonstd::span is just an
// alias for std::span (zero overhead). At earlier standards, it's a
// drop-in polyfill with the same interface.
//
// Why not <span> and std::span? Below C++20, std::span isn't a standard
// type — providing it would be a non-conforming pretense. Use nonstd::span
// (or alias it locally) to keep your code portable across standards.

#include <nonstd/span.hpp>

// Process a buffer without knowing its storage — could be a stack array,
// heap buffer, or std::array. The span carries the size.
int sum(nonstd::span<const int> values) {
    int total = 0;
    for (auto v : values) total += v;
    return total;
}

// Fill a buffer via span — the callee can't accidentally overflow.
void fill_sequence(nonstd::span<int> buf) {
    for (size_t i = 0; i < buf.size(); ++i) {
        buf[i] = static_cast<int>(i + 1);
    }
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 5000) delay(10);

    Serial.println("[nonstd-lite] span_demo");

    // span from a C array — no explicit size parameter needed
    int readings[] = {10, 20, 30, 40, 50};
    Serial.print("Sum: ");
    Serial.println(sum(readings));  // prints 150

    // span carries the size
    nonstd::span<int> view(readings);
    Serial.print("Size: ");
    Serial.println(static_cast<int>(view.size()));

    // Subspan — first 3 elements
    auto first3 = view.first(3);
    Serial.print("First 3 sum: ");
    Serial.println(sum(first3));  // prints 60

    // Fill via span — safe, size-aware
    int buffer[8] = {};
    fill_sequence(buffer);
    Serial.print("Filled: ");
    for (auto v : buffer) {
        Serial.print(v);
        Serial.print(' ');
    }
    Serial.println();
}

void loop() {}
