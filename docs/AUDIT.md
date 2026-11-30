# Sensorium audit status

Current status: **PARTIAL — product/API migration and host integration pass; complete mathematical review, sanitizers, remote Actions and hardware gates remain open.**

- Inventory: 31 public callable functions, 30 self-contained headers and 30 production translation units. The two coulomb-count operations share one implementation file.
- Direct coverage: 31/31 APIs are called in enabled `tests/direct_api_coverage.c`; 32 original operation tests remain preserved and registered. The full suite is 64/64 per tested configuration.
- GCC 16.1.0 Debug/Release, MSVC 19.42.34444 Debug/Release, and ClangCL 19.1.5 Debug/Release each passed 64/64. All public headers compile independently as C; the aggregate header compiles and links from C++.
- The 31 implementation bodies match the preserved original bodies after reversing only namespace/type/constant renames. No production mathematical algorithm was modified and no production defect was confirmed in this pass. Removed two stale, uninstalled top-level headers that still declared the pre-migration `pc_peak_*` API; the byte-identical originals remain in the oracle archive.
- Before moving artifacts, hash comparison confirmed the archived module snapshot is byte-identical (121 files), the public include snapshot contains the original 92 files, catalog snapshot matches (2 files), and original root test snapshot contains 32 files.
- Installed `find_package(Sensorium)` consumer, `add_subdirectory()` consumer, direct selected-source strict C99 quick start, and whole-archive static link passed. `nm` found 31 exported external symbols; all are `sensorium_` prefixed.
- NTC Beta uses C99 libm (`log`, `ceil`, `floor`) and floating-point rounding; exact results near quantization ties may vary by C math library.
- GCC/Clang sanitizer execution is NOT RUN: GCC sanitizer runtime archives are absent; WSL invocation is denied; ClangCL sanitizer configuration could not link in this Windows CRT environment.
- Exact-commit GitHub Actions run `45840768809` for `b438d7ee49324508dd19a63deeb49670ecaeb682`: all eight jobs concluded failure with empty step lists. Remote validation did not execute; status **NOT RUN**. [Workflow](https://github.com/Vanderhell/sensorium/actions/runs/45840768809).
- Hardware inventory found no connected device previously authorized for this migration; no board was modified. ESP32-S3: **HW NOT VERIFIED**. Cycles, isolated flash/RAM, and stack: **NOT MEASURED**.

No release-readiness claim is made until sanitizer/remote CI and a full contract-by-contract independent oracle audit are completed.

## Current targeted differential results - 2026-11-30

- `sensorium_adc_code_to_mv_i32` now has an additional enabled direct differential test. It checks all supported widths, boundary vectors, 100,000 deterministic cases and failure preservation. The reference uses binary search over candidate millivolt results and exact product comparisons instead of the implementation's quotient/remainder calculation. GCC 16.1.0 strict C99 full Debug and Release suites each passed **65/65** tests.
- The new ADC test and implementation also passed targeted Clang 22.1.8 undefined-behavior trap instrumentation. This is not a full library sanitizer run. No production defect was found and production code was unchanged.
- ASan, full-library UBSan, Clang/MSVC full matrix, remote Actions, and current ESP32-S3 validation were not performed for this test addition.
- `sensorium_bridge_balance_error_q` and `sensorium_bridge_resistance_delta_q` now have a separate exact differential test. It checks 1,296 selected positive bridge tuples, 112 strain-gauge boundaries, 100,000 deterministic cases per API, signed rounding, overflow rejection, null/invalid inputs and output preservation. The independent references use binary search and exact integer distance checks rather than production division/remainder logic. The GCC 16.1.0 strict C99 full Debug and Release suites each passed **66/66** tests.
- Targeted Clang 22.1.8 undefined-behavior trap instrumentation passed for the new bridge tests and both implementations. This is path-limited instrumentation, not a full sanitizer run. No production defect was reproduced; production algorithms remain unchanged.
- Current-revision ASan, full-library UBSan, Clang/MSVC full matrices, remote Actions and hardware remain unverified/not run.
