# Audit summary

## Public API and build

- 31 public callable functions are declared across 30 public headers.
- The C99 implementation is organized into 30 production translation units.
- CMake exports the Sensorium static library and supports installed-package and add_subdirectory consumption.
- All 31 APIs are called in the enabled direct-coverage test. Direct calls do not prove complete semantic coverage.

## Host validation

- GCC 16.1.0 strict C99 Debug and Release: 66/66 CTest PASS each on the current test revision.
- MSVC 19.42 and ClangCL 19.1.5 Debug/Release: 64/64 PASS each on the preceding test revision.
- Targeted Clang undefined-behavior trap instrumentation passed for the ADC conversion and bridge differential tests with their implementation units. This is path-limited evidence, not a whole-library sanitizer result.
- Installed-package and add_subdirectory consumers, selected-source C99 integration, C++ inclusion/linking, and whole-archive static linking passed local checks.

NTC beta conversion uses C99 libm functions. Results near floating-point quantization ties may depend on the target math library.

## Remaining limits

- AddressSanitizer and whole-library UndefinedBehaviorSanitizer: NOT RUN.
- Current ESP32-S3 API validation: HW NOT VERIFIED.
- Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED.
- The recorded finite tests do not establish exhaustive correctness across all input values.