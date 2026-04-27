# nonstd-lite-bundle

C++ standard library polyfills for embedded platforms, bundled for easy use with Arduino and PlatformIO.

Provides `optional`, `string_view`, `variant`, `span`, `expected`, `any`, and `byte` as `nonstd::` types on every supported platform — including AVR — at C++11 and later. On platforms and standards where the real `std::` type exists, the `nonstd::` form is a zero-overhead alias for it.

## Quick Start

```cpp
#include <nonstd/optional.hpp>
#include <nonstd/string_view.hpp>

nonstd::optional<int> parse_int(nonstd::string_view s) {
    if (s.empty()) return nonstd::nullopt;
    int result = 0;
    for (auto c : s) {
        if (c < '0' || c > '9') return nonstd::nullopt;
        result = result * 10 + (c - '0');
    }
    return result;
}
```

This code compiles unchanged at C++11 through C++23 on every supported platform. At C++17+ where the toolchain provides `std::optional`, `nonstd::optional` is just an alias. On platforms or standards where it isn't, the polyfill activates transparently.

## Installation

**PlatformIO:**
```ini
lib_deps = nonstd-lite-bundle
```

**Arduino IDE:** Download this repository as a ZIP and install via *Sketch > Include Library > Add .ZIP Library*.

## How It Works

The recommended pattern is to use the `nonstd::` namespace and include the per-type wrapper:

```cpp
#include <nonstd/optional.hpp>     // nonstd::optional<T>
#include <nonstd/string_view.hpp>  // nonstd::string_view
#include <nonstd/variant.hpp>      // nonstd::variant<Ts...>
#include <nonstd/span.hpp>         // nonstd::span<T>
#include <nonstd/expected.hpp>     // nonstd::expected<T, E>
#include <nonstd/any.hpp>          // nonstd::any
#include <nonstd/byte.hpp>         // nonstd::byte
```

Each wrapper:

1. Uses the real `std::` implementation when the toolchain has it at the current C++ standard (C++17 for `optional` / `string_view` / `variant` / `any`, C++20 for `span`, C++23 for `expected`).
2. Activates the [nonstd-lite polyfill](https://github.com/martinmoene/nonstd-lite) (back to C++11) when it doesn't.
3. Sets reasonable defaults for embedded toolchains (e.g. disabling `std::ostream` insertion for `string_view` on platforms without `<ostream>`).

Your code always says `nonstd::optional`, `nonstd::span`, etc. The implementation switches under the hood.

### Why not just `std::optional` everywhere?

The bundle ships shim headers at `<optional>`, `<string_view>`, `<variant>`, `<span>`, `<any>`, and `<expected>` for users who want the "write `std::X` anywhere" experience. By default these are **strict**: each shim only makes `std::X` available at the C++ standard the feature was actually introduced in (C++17 / C++20 / C++23). At earlier standards, `std::X` is intentionally not defined — use `nonstd::X` instead.

This avoids two foot-guns:

- Pretending `std::span` exists at C++17 (it doesn't, in any standard).
- Subtle silent-bypass cases where a competing library on the include path defines an empty `<span>` first, leaving your code thinking it has `std::span` when it doesn't.

To opt into pragmatic mode (inject `std::X` at any standard, accepting the caveats), define `NONSTD_LITE_PROMOTE_TO_STD` before including any headers.

To disable `std::` injection entirely (use only `nonstd::`), define `NONSTD_LITE_NO_STD_INJECTION`.

## Examples

| Example | What it demonstrates |
|---------|---------------------|
| [optional_demo](examples/optional_demo/) | Parse-or-fail with `nonstd::optional`, `value_or()` defaults |
| [string_view_demo](examples/string_view_demo/) | Zero-allocation string operations, key-value parsing |
| [variant_demo](examples/variant_demo/) | Type-safe sensor readings with `nonstd::variant` |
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

AVR platforms (Arduino Uno, Nano Every) need [avr-libstdcpp](https://github.com/modm-io/avr-libstdcpp) to provide the C++ standard library headers. With avr-libstdcpp installed and the project at C++17, `<nonstd/optional.hpp>` and friends work natively — `nonstd::optional` resolves to `std::optional`, the polyfill stays inert.

**PlatformIO:**
```ini
lib_deps =
    https://github.com/m-mcgowan/avr-libstdcpp.git#add-library-json
    nonstd-lite-bundle
build_unflags = -std=gnu++11
build_flags = -std=gnu++17
```

**Arduino IDE:** Install avr-libstdcpp as a ZIP library and set `-std=gnu++17` via `platform.local.txt`.

> **Note:** The bundle works on AVR for the full set of types — `nonstd::span`, `nonstd::expected`, etc. — even at C++17 where avr-libstdcpp doesn't ship those. The bundle's wrappers smooth over toolchain gaps (disabling `std::ostream` insertion in `string_view`, supplying a minimal `<exception>`, etc.).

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

Use `nonstd::` types in your public API:

```cpp
#include <nonstd/optional.hpp>
#include <nonstd/string_view.hpp>

nonstd::optional<int> find(nonstd::string_view key);
```

This works at C++11 and later on every platform. On C++17+ with a real `std::optional`/`std::string_view` available, the `nonstd::` form is an alias — clients can pass `std::optional<int>` to your API for free. Below C++17, your library still compiles and works using the polyfill.

If you'd rather expose `std::optional` directly in your public API and require clients at C++17+, do that — the bundle's strict-mode shims (`<optional>`, `<string_view>`, etc.) make `std::optional` available wherever the toolchain provides it, and it's intentionally absent at lower standards so your API contract stays honest.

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

## Contributing

See [docs/dev.md](docs/dev.md) for how to regenerate the compatibility matrix locally and iterate on a single platform/example combo.

## License

Boost Software License 1.0 (BSL-1.0) — same as the upstream nonstd-lite libraries. See [LICENSE](LICENSE).
