# nonstd-lite-bundle

C++ standard library polyfills for embedded platforms, bundled for easy use with Arduino and PlatformIO.

Provides `optional`, `string_view`, `variant`, `span`, `expected`, `any`, and `byte` on platforms where the C++17/20/23 standard library headers are missing (such as AVR Arduino).

## Credits

This library is a convenience bundle of **Martin Moene's excellent [nonstd-lite](https://github.com/martinmoene/nonstd-lite) libraries**. All polyfill implementations are his work. This project simply packages them together with Arduino and PlatformIO library metadata for easy installation on embedded platforms.

| Library | Author | Version | License |
|---------|--------|---------|---------|
| [optional-lite](https://github.com/martinmoene/optional-lite) | Martin Moene | 3.6.0 | BSL-1.0 |
| [string-view-lite](https://github.com/martinmoene/string-view-lite) | Martin Moene | 1.8.0 | BSL-1.0 |
| [variant-lite](https://github.com/martinmoene/variant-lite) | Martin Moene | 3.0.0 | BSL-1.0 |
| [span-lite](https://github.com/martinmoene/span-lite) | Martin Moene | 0.9.2 | BSL-1.0 |
| [expected-lite](https://github.com/martinmoene/expected-lite) | Martin Moene | 0.9.0 | BSL-1.0 |
| [any-lite](https://github.com/martinmoene/any-lite) | Martin Moene | 0.4.0 | BSL-1.0 |
| [byte-lite](https://github.com/martinmoene/byte-lite) | Martin Moene | 0.3.0 | BSL-1.0 |

## Why?

Many embedded platforms (AVR, some ARM boards) ship with incomplete C++ standard library support. Features like `std::optional` and `std::string_view` are missing even when the compiler supports the language features of C++17. This forces library authors to either avoid modern C++ vocabulary types or maintain platform-specific workarounds.

The nonstd-lite libraries solve this with high-quality, header-only, C++11 polyfill implementations that auto-detect when the real `std::` implementation is available and defer to it. On platforms with full C++17 support (ESP32, modern STM32), `nonstd::optional` is just an alias for `std::optional` — zero overhead.

## Installation

**PlatformIO:**
```ini
lib_deps = nonstd-lite-bundle
```

**Arduino IDE:** Download this repository as a ZIP and install via *Sketch > Include Library > Add .ZIP Library*.

## Usage

Include individual headers as needed:

```cpp
#include <nonstd/optional.hpp>
#include <nonstd/string_view.hpp>

nonstd::optional<int> find_value(nonstd::string_view key) {
    if (key == "answer") return 42;
    return nonstd::nullopt;
}
```

Or include everything:

```cpp
#include <nonstd-lite.hpp>
```

### How auto-detection works

Each header checks `__cplusplus` and `__has_include` to determine if the real standard library header is available. If it is, `nonstd::optional` (etc.) becomes an alias for `std::optional`. If not, a standalone C++11 implementation is used.

This means:
- **On ESP32 (gcc 14, C++23):** `nonstd::optional` = `std::optional` (zero overhead)
- **On AVR (gcc 7, C++17 but no STL):** `nonstd::optional` = polyfill implementation
- **On desktop (any modern compiler):** `nonstd::optional` = `std::optional`

### For library authors

Add this as a dependency and use `nonstd::` types in your API. Your library will compile on every platform without requiring users to change their build settings:

```json
{
    "dependencies": {
        "nonstd-lite-bundle": "*"
    }
}
```

## License

Boost Software License 1.0 (BSL-1.0) — same as the upstream nonstd-lite libraries.
See [LICENSE](LICENSE) for details.
