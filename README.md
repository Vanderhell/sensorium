<p align="center"><img src="assets/banner.svg" alt="Sensorium"></p>

# Sensorium

[![C99 CI](https://github.com/Vanderhell/sensorium/actions/workflows/ci.yml/badge.svg)](https://github.com/Vanderhell/sensorium/actions/workflows/ci.yml)

Sensor sampling, calibration, fusion, filtering, and measurement transforms.

## Capabilities

Sensorium provides 31 C99 operations for sensor conversion, calibration tables, analog front ends, motor feedback, signal state, and environmental estimates. Most operations use fixed-width integer or fixed-point arithmetic. The NTC Beta model uses the C99 math library (`log`, `ceil`, and `floor`); no third-party dependency is required.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation

## Quick start

```c
#include <sensorium/sensorium_adc_code_to_mv_i32.h>
#include <stdint.h>

int main(void) {
    int32_t millivolts;
    if (!sensorium_adc_code_to_mv_i32(2048u, 3300u, 12u, &millivolts)) return 1;
    return millivolts == 1650 ? 0 : 2;
}
```

## Build and test

```sh
cmake -S . -B build -DSENSORIUM_BUILD_TESTS=ON -DSENSORIUM_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For CMake integration, link `Sensorium::Sensorium` from `add_subdirectory()` or use `find_package(Sensorium CONFIG REQUIRED)` after installation. For direct source integration, include the selected `sensorium/...` header and compile the matching `src/*.c` file; the Beta temperature source additionally needs the C math library on platforms where it is separate (`libm`).

## Validation status

## Documentation

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
