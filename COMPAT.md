# Library Compatibility Report: nonstd-lite-bundle v1.0.0

Generated: 2026-03-31

## Summary

| Platform | Min Standard | Examples |
|----------|-------------|----------|
| avr-uno | — | 0/4 |
| esp32s3-arduino-v3 | c++11 | 4/4 |
| rp2040-pico | c++11 | 4/4 |
| stm32-nucleo-f411re | c++11 | 4/4 |

## Detail

| Example | avr-uno c++11 | avr-uno c++14 | avr-uno c++17 | esp32s3-arduino-v3 c++11 | esp32s3-arduino-v3 c++14 | esp32s3-arduino-v3 c++17 | esp32s3-arduino-v3 c++20 | esp32s3-arduino-v3 c++23 | esp32s3-arduino-v3 c++26 | rp2040-pico c++11 | rp2040-pico c++14 | rp2040-pico c++17 | rp2040-pico c++20 | rp2040-pico c++23 | stm32-nucleo-f411re c++11 | stm32-nucleo-f411re c++14 | stm32-nucleo-f411re c++17 | stm32-nucleo-f411re c++20 |
|---------|---------------|---------------|---------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|-------------------|-------------------|-------------------|-------------------|-------------------|---------------------------|---------------------------|---------------------------|---------------------------|
| optional_demo | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| span_demo | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| string_view_demo | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| variant_demo | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |

## Failures

### avr-uno c++17: optional_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

### avr-uno c++17: span_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

### avr-uno c++17: string_view_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

### avr-uno c++17: variant_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

