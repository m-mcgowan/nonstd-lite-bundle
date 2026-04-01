# Library Compatibility Report: nonstd-lite-bundle v1.0.0

Generated: 2026-03-31

## Summary

| Platform | Min Standard | Examples |
|----------|-------------|----------|
| avr-uno | — | 0/4 |
| esp32s3-arduino-v3 | — | 2/4 |
| esp8266-nodemcu | — | 0/4 |
| megaavr-nano-every | — | 0/4 |
| nrf52840-nano33ble | c++11 | 4/4 |
| rp2040-pico | c++11 | 4/4 |
| samd21-zero | c++11 | 4/4 |
| samd51-feather-m4 | c++11 | 4/4 |
| stm32-nucleo-f411re | c++11 | 4/4 |
| teensy41 | c++11 | 4/4 |
| uno-r4-minima | c++11 | 4/4 |

## Detail

| Example | avr-uno c++11 | avr-uno c++14 | avr-uno c++17 | esp32s3-arduino-v3 c++11 | esp32s3-arduino-v3 c++14 | esp32s3-arduino-v3 c++17 | esp32s3-arduino-v3 c++20 | esp32s3-arduino-v3 c++23 | esp32s3-arduino-v3 c++26 | esp8266-nodemcu c++11 | esp8266-nodemcu c++14 | esp8266-nodemcu c++17 | megaavr-nano-every c++11 | megaavr-nano-every c++14 | megaavr-nano-every c++17 | nrf52840-nano33ble c++11 | nrf52840-nano33ble c++14 | nrf52840-nano33ble c++17 | nrf52840-nano33ble c++20 | rp2040-pico c++11 | rp2040-pico c++14 | rp2040-pico c++17 | rp2040-pico c++20 | rp2040-pico c++23 | samd21-zero c++11 | samd21-zero c++14 | samd21-zero c++17 | samd51-feather-m4 c++11 | samd51-feather-m4 c++14 | samd51-feather-m4 c++17 | stm32-nucleo-f411re c++11 | stm32-nucleo-f411re c++14 | stm32-nucleo-f411re c++17 | stm32-nucleo-f411re c++20 | teensy41 c++11 | teensy41 c++14 | teensy41 c++17 | teensy41 c++20 | uno-r4-minima c++11 | uno-r4-minima c++14 | uno-r4-minima c++17 | uno-r4-minima c++20 |
|---------|---------------|---------------|---------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|-----------------------|-----------------------|-----------------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|--------------------------|-------------------|-------------------|-------------------|-------------------|-------------------|-------------------|-------------------|-------------------|-------------------------|-------------------------|-------------------------|---------------------------|---------------------------|---------------------------|---------------------------|----------------|----------------|----------------|----------------|---------------------|---------------------|---------------------|---------------------|
| optional_demo | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| span_demo | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| string_view_demo | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| variant_demo | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | FAIL | FAIL | FAIL | FAIL | FAIL | FAIL | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |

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

### esp32s3-arduino-v3 c++26: optional_demo
```
TypeError: argument should be a str or an os.PathLike object where __fspath__ returns a str, not 'NoneType':
```

### esp32s3-arduino-v3 c++26: span_demo
```
TypeError: argument should be a str or an os.PathLike object where __fspath__ returns a str, not 'NoneType':
```

### esp8266-nodemcu c++17: optional_demo
```
/Users/mat/.platformio/packages/framework-arduinoespressif8266/cores/esp8266/WString.h:411:39: error: 'is_same_v' is not a member of 'std'; did you mean 'is_same'?
```

### esp8266-nodemcu c++17: span_demo
```
/Users/mat/.platformio/packages/framework-arduinoespressif8266/cores/esp8266/WString.h:411:39: error: 'is_same_v' is not a member of 'std'; did you mean 'is_same'?
```

### esp8266-nodemcu c++17: string_view_demo
```
/Users/mat/.platformio/packages/framework-arduinoespressif8266/cores/esp8266/WString.h:411:39: error: 'is_same_v' is not a member of 'std'; did you mean 'is_same'?
```

### esp8266-nodemcu c++17: variant_demo
```
/Users/mat/.platformio/packages/framework-arduinoespressif8266/cores/esp8266/WString.h:411:39: error: 'is_same_v' is not a member of 'std'; did you mean 'is_same'?
```

### megaavr-nano-every c++17: optional_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

### megaavr-nano-every c++17: span_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

### megaavr-nano-every c++17: string_view_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

### megaavr-nano-every c++17: variant_demo
```
lib/nonstd-lite-bundle/include/nonstd/optional.hpp:221:10: fatal error: utility: No such file or directory
```

