# nonstd-lite-bundle

C++ standard library polyfills for embedded platforms, bundled for easy use with Arduino and PlatformIO.

Provides `optional`, `string_view`, `variant`, `span`, `expected`, `any`, and `byte` on platforms where the C++17/20/23 standard library headers are missing. Write standard C++ and it just works — on every platform.

## Quick Start

```cpp
#include <optional>
#include <string_view>

std::optional<int> parse_int(std::string_view s) {
    if (s.empty()) return std::nullopt;
    int result = 0;
    for (auto c : s) {
        if (c < '0' || c > '9') return std::nullopt;
        result = result * 10 + (c - '0');
    }
    return result;
}
```

This code compiles unchanged on ESP32 (uses real `std::optional`), STM32 (uses real `std::optional`), and platforms with incomplete standard libraries (uses polyfill, injected into `std::`).

## Installation

**PlatformIO:**
```ini
lib_deps = nonstd-lite-bundle
```

**Arduino IDE:** Download this repository as a ZIP and install via *Sketch > Include Library > Add .ZIP Library*.

## How It Works

This library provides shim headers named `<optional>`, `<string_view>`, `<variant>`, `<span>`, `<expected>`, and `<any>`. When your code does `#include <optional>`:

1. The compiler finds our shim header first (via the library include path)
2. The shim checks if the real `<optional>` exists using `__has_include_next`
3. **If it exists**: includes the real header — zero overhead, your code uses `std::optional` directly
4. **If it doesn't**: includes the nonstd-lite polyfill and injects it into `namespace std`

You write `std::optional`, `std::string_view`, etc. everywhere. The polyfill is invisible.

### Disabling std:: injection

If you prefer to use the `nonstd::` namespace explicitly (or encounter conflicts), define `NONSTD_LITE_NO_STD_INJECTION` before including any headers:

```cpp
#define NONSTD_LITE_NO_STD_INJECTION
#include <nonstd/optional.hpp>

nonstd::optional<int> value = 42;  // explicit namespace
```

## Examples

| Example | What it demonstrates |
|---------|---------------------|
| [optional_demo](examples/optional_demo/) | Parse-or-fail with `std::optional`, `value_or()` defaults |
| [string_view_demo](examples/string_view_demo/) | Zero-allocation string operations, key-value parsing |
| [variant_demo](examples/variant_demo/) | Type-safe sensor readings with `std::variant` |
| [span_demo](examples/span_demo/) | Safe array views, subspans, size-aware buffer filling |

## Platform Compatibility

Tested across 11 Arduino ecosystem platforms with [embedded-cpp-compat-check](https://github.com/m-mcgowan/embedded-cpp-compat-check). All 4 examples pass at every supported C++ standard.

| Platform | Status | Standards |
|----------|--------|-----------|
| STM32 Nucleo F411RE | **PASS** | c++11–c++20 |
| Arduino Zero (SAMD21) | **PASS** | c++11–c++17 |
| Adafruit Feather M4 (SAMD51) | **PASS** | c++11–c++17 |
| Arduino Nano 33 BLE (nRF52840) | **PASS** | c++11–c++20 |
| Raspberry Pi Pico (RP2040) | **PASS** | c++11–c++23 |
| Teensy 4.1 (i.MX RT1062) | **PASS** | c++11–c++20 |
| Arduino Uno R4 Minima (RA4M1) | **PASS** | c++11–c++20 |
| ESP32-S3 | **PASS** | c++11–c++23 |
| AVR Arduino Uno | **PASS** (with avr-libstdcpp) | c++17 |
| megaAVR Nano Every | **PASS** (with avr-libstdcpp) | c++17 |
| ESP8266 NodeMCU | **PASS** | c++17 (default only, cannot override) |

On platforms with real standard library support (all ARM, ESP32, ESP8266), the shims are transparent — they delegate to the real `std::` headers via `__has_include_next`. The polyfill implementations only activate on platforms where the headers are missing.

See **[Platform Setup Guide](docs/platform-setup.md)** for detailed per-platform instructions, including how to set the C++ standard and what libraries to add.

### AVR Setup

AVR platforms (Arduino Uno, Nano Every) need [avr-libstdcpp](https://github.com/modm-io/avr-libstdcpp) to provide a C++ standard library. With avr-libstdcpp at C++17, `std::optional`, `std::string_view`, `std::variant` etc. work natively — no polyfill needed.

**PlatformIO:**
```ini
lib_deps =
    https://github.com/modm-io/avr-libstdcpp.git
build_unflags = -std=gnu++11
build_flags = -std=gnu++17
```

**Arduino IDE:** Install avr-libstdcpp as a ZIP library and set `-std=gnu++17` via `platform.local.txt`.

nonstd-lite-bundle is only needed on AVR if you want to write code at C++11/14 that uses C++17 vocabulary types via the `nonstd::` namespace. For most users, avr-libstdcpp alone is sufficient.

## For Library Authors

Add this as a dependency so your library compiles on every platform:

**library.json:**
```json
{
    "dependencies": {
        "nonstd-lite-bundle": "*"
    }
}
```

Then use standard `std::` types in your API — `std::optional<T>`, `std::string_view`, `std::span<T>`. On platforms with full C++17 support, the polyfill is never activated. On platforms without, it kicks in automatically.

### Using nonstd:: directly

You can also include the nonstd-lite headers directly if you prefer explicit namespacing:

```cpp
#include <nonstd/optional.hpp>
#include <nonstd/string_view.hpp>

nonstd::optional<int> find(nonstd::string_view key);
```

The `nonstd::` types auto-alias to `std::` when the real implementation is available.

## Credits

This library is a convenience bundle of **[Martin Moene's](https://github.com/martinmoene) excellent [nonstd-lite](https://github.com/martinmoene/nonstd-lite) libraries**. All polyfill implementations are his work. This project packages them with Arduino/PlatformIO metadata and transparent `std::` shim headers.

| Library | Version | Source |
|---------|---------|--------|
| [optional-lite](https://github.com/martinmoene/optional-lite) | 3.6.0 | BSL-1.0 |
| [string-view-lite](https://github.com/martinmoene/string-view-lite) | 1.8.0 | BSL-1.0 |
| [variant-lite](https://github.com/martinmoene/variant-lite) | 3.0.0 | BSL-1.0 |
| [span-lite](https://github.com/martinmoene/span-lite) | 0.9.2 | BSL-1.0 |
| [expected-lite](https://github.com/martinmoene/expected-lite) | 0.9.0 | BSL-1.0 |
| [any-lite](https://github.com/martinmoene/any-lite) | 0.4.0 | BSL-1.0 |
| [byte-lite](https://github.com/martinmoene/byte-lite) | 0.3.0 | BSL-1.0 |

## Updating

Run `scripts/update-headers.sh` to check for and download the latest upstream versions. Use `--check` to only report available updates without downloading.

## License

Boost Software License 1.0 (BSL-1.0) — same as the upstream nonstd-lite libraries. See [LICENSE](LICENSE).
