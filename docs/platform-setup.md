# Platform Setup Guide

How to get modern C++ features on every Arduino platform. Each section shows what you need to add to your project.

## Already Good (no setup needed)

These platforms ship with full C++17 standard library support. Just write `std::optional`, `std::string_view`, etc. and it works.

### ESP32-S3 / ESP32 (pioarduino)

Default standard: **C++23** (gcc 14). All vocabulary types available out of the box.

```ini
[env:esp32s3]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/55.03.36/platform-espressif32.zip
board = esp32-s3-devkitm-1
framework = arduino
```

### ESP8266 NodeMCU

Default standard: **C++17** (gcc 10.3). Full standard library at the default standard.

**Important:** Do not override the C++ standard with `build_flags`. The ESP8266 Arduino framework breaks when its default flags are modified.

```ini
[env:esp8266]
platform = espressif8266
board = nodemcuv2
framework = arduino
; Do NOT add build_flags or build_unflags for -std=
```

### STM32 Nucleo F411RE

Default standard: **C++17** (gcc 12). Full standard library.

```ini
[env:stm32]
platform = ststm32
board = nucleo_f411re
framework = arduino
```

To use C++20:
```ini
build_unflags = -std=gnu++17
build_flags = -std=gnu++20
```

## Need a Polyfill for C++11/14

These platforms have full standard library support at C++17, but if your project targets C++11 or C++14 (for broader compatibility), add nonstd-lite-bundle to get vocabulary types like `std::optional` and `std::string_view`.

### Arduino Zero / MKR (SAMD21)

Default standard: **C++11** (gcc 7.2). Limited standard library at C++11.

```ini
[env:zero]
platform = atmelsam
board = zeroUSB
framework = arduino
lib_deps = https://github.com/m-mcgowan/nonstd-lite-bundle.git
```

To get C++17 natively (no polyfill needed):
```ini
build_unflags = -std=gnu++11
build_flags = -std=gnu++17
```

### Adafruit Feather M4 (SAMD51)

Default standard: **C++11** (gcc 7.2). Same toolchain as SAMD21 but with Cortex-M4F.

```ini
[env:feather_m4]
platform = atmelsam
board = adafruit_feather_m4
framework = arduino
lib_deps = https://github.com/m-mcgowan/nonstd-lite-bundle.git
```

### Arduino Nano 33 BLE (nRF52840)

Default standard: **C++11** (gcc 9.3). Good standard library when upgraded to C++17.

```ini
[env:nano33ble]
platform = nordicnrf52
board = nano33ble
framework = arduino
lib_deps = https://github.com/m-mcgowan/nonstd-lite-bundle.git
```

To use C++17 natively:
```ini
build_unflags = -std=gnu++11
build_flags = -std=gnu++17
```

### Raspberry Pi Pico (RP2040)

Default standard: **C++17** (gcc 14 via Arduino mbed). Full standard library at C++17.

```ini
[env:pico]
platform = raspberrypi
board = pico
framework = arduino
```

For C++20/23:
```ini
build_unflags = -std=gnu++17
build_flags = -std=gnu++20
```

### Teensy 4.1 (i.MX RT1062)

Default standard: **C++14** (gcc 11). Some standard library gaps at C++14.

```ini
[env:teensy41]
platform = teensy
board = teensy41
framework = arduino
lib_deps = https://github.com/m-mcgowan/nonstd-lite-bundle.git
```

To use C++17 natively:
```ini
build_unflags = -std=gnu++14
build_flags = -std=gnu++17
```

### Arduino Uno R4 Minima (Renesas RA4M1)

Default standard: **C++17** (gcc 12). Full standard library at C++17.

```ini
[env:uno_r4]
platform = renesas-ra
board = uno_r4_minima
framework = arduino
```

## Need avr-libstdcpp

AVR platforms ship with `avr-libc` which has minimal C++ standard library support. Add [avr-libstdcpp](https://github.com/modm-io/avr-libstdcpp) to get `<type_traits>`, `<optional>`, `<string_view>`, `<variant>`, and more.

### Arduino Uno (ATmega328P)

Default standard: **C++11** (gcc 7.3). Almost no standard library.

```ini
[env:uno]
platform = atmelavr
board = uno
framework = arduino
lib_deps = https://github.com/m-mcgowan/avr-libstdcpp.git#add-library-json
build_unflags = -std=gnu++11
build_flags = -std=gnu++17
```

This brings AVR from **35% to 79%** C++ feature support.

**Flash/RAM impact:** ~1.5KB flash for `std::optional<int>` usage. Fits in the Uno's 32KB flash.

### Arduino Nano Every (ATmega4809)

Same setup as Arduino Uno — uses the same avr-gcc toolchain.

```ini
[env:nano_every]
platform = atmelmegaavr
board = nano_every
framework = arduino
lib_deps = https://github.com/m-mcgowan/avr-libstdcpp.git#add-library-json
build_unflags = -std=gnu++11
build_flags = -std=gnu++17
```

## Arduino IDE

The Arduino IDE doesn't have `platformio.ini`. To change the C++ standard:

1. Find your board's `platform.txt` (in the Arduino packages directory)
2. Create `platform.local.txt` in the same directory
3. Add: `compiler.cpp.extra_flags=-std=gnu++17`

For libraries, install them as ZIP files via *Sketch > Include Library > Add .ZIP Library*.

Note: `platform.local.txt` overrides are board-package-specific and get reset when the board package updates. PlatformIO is recommended for reproducible C++ standard configuration.
