# Contributing

Keep the library portable C99, preserve the public contracts, and add deterministic tests for behavior changes. Build and run `ctest` in Debug and Release with `SENSORIUM_BUILD_TESTS=ON` and `SENSORIUM_STRICT_WARNINGS=ON`. Do not introduce mandatory heap allocation, OS dependencies, or third-party libraries.
