# Testing

## Run the test suite

```sh
cmake -S . -B build -DSENSORIUM_BUILD_TESTS=ON -DSENSORIUM_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory and CMAKE_BUILD_TYPE=Release for optimized builds.

## Recorded results

| Compiler | Debug | Release | Scope |
|---|---:|---:|---|
| GCC 16.1.0 | 66/66 PASS | 66/66 PASS | Current test revision |
| MSVC 19.42 | 64/64 PASS | 64/64 PASS | Preceding test revision |
| ClangCL 19.1.5 | 64/64 PASS | 64/64 PASS | Preceding test revision |

The current direct-coverage test calls all 31 public APIs. The latest GCC suite includes independent deterministic differential tests for the ADC conversion and bridge calculations. Each checks 100,000 fixed-seed cases per applicable operation along with boundary, rounding, overflow, invalid-input, and output-preservation cases. These results cover the stated test inputs and do not prove all-input correctness.

Targeted Clang undefined-behavior trap instrumentation passed for the ADC and bridge tests and their production implementation units. It is not a full-library sanitizer run.

ASan and whole-library UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED.

## Integration

Local checks passed for installed CMake package consumption, add_subdirectory consumption, a selected-source C99 example, C++ header inclusion/linking, and whole-archive static linking.