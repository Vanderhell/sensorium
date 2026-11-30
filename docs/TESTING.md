# Testing

## Local commands

```sh
cmake -S . -B build -DSENSORIUM_BUILD_TESTS=ON -DSENSORIUM_STRICT_WARNINGS=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake -S . -B build-release -DSENSORIUM_BUILD_TESTS=ON -DSENSORIUM_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```

## Results for the current source revision

- GCC 16.1.0 strict C99, Debug and Release: **66/66 CTest PASS** in each configuration after adding the ADC and bridge arithmetic differential tests.
- Clang 22.1.8: ADC and bridge differential tests plus their three production units passed targeted `-fsanitize=undefined -fsanitize-trap=all` instrumentation with the GNU Windows target. This checks only these selected paths; it is not a full-library UBSan runtime result. The MSVC-target Clang driver could not link because Windows CRT import libraries are unavailable.
- ASan: **NOT RUN**. Full-library UBSan and full Clang/MSVC matrices were not rerun for this revision.

## Previous full compiler matrix

- GCC 16.1.0: Debug 64/64 PASS; Release 64/64 PASS.
- MSVC 19.42.34444: Debug 64/64 PASS; Release 64/64 PASS.
- ClangCL 19.1.5: Debug 64/64 PASS; Release 64/64 PASS.
- These results are for the preceding source revision, before the two additional differential tests below.
- GCC 16.1.0 strict C99, Debug and Release: **65/65 CTest PASS** in each configuration after adding the ADC conversion differential test.
- Clang 22.1.8: the ADC differential test plus production implementation passed targeted `-fsanitize=undefined -fsanitize-trap=all` instrumentation with the GNU Windows target. This is limited to that test and implementation; it is not a full-library UBSan runtime result. The MSVC-target Clang driver could not link because the Windows CRT import libraries are unavailable.
- GCC 16.1.0: Debug 64/64 PASS; Release 64/64 PASS.
- MSVC 19.42.34444: Debug 64/64 PASS; Release 64/64 PASS.
- ClangCL 19.1.5: Debug 64/64 PASS; Release 64/64 PASS.
- Standalone Clang GNU-style Windows driver: NOT RUN; the installed Windows link environment lacks required CRT import libraries. ClangCL completed both configurations.
- ASan/UBSan: NOT RUN locally. This WinLibs GCC installation does not provide `libasan`/`libubsan`; WSL access was denied. ClangCL ASan configuration could not link against the installed Windows runtime.
- GitHub Actions on commit `b438d7ee49324508dd19a63deeb49670ecaeb682`: run `45840768809` failed in all eight jobs before any step executed (`steps: []`). No remote build/test was executed; mark remote CI **NOT RUN**, not test failure/PASS. [Workflow](https://github.com/Vanderhell/sensorium/actions/runs/45840768809).
- ESP32-S3: **HW NOT VERIFIED**; no currently connected board is authorized for this run.

Each matrix entry runs 64 CTest checks: 33 operation test programs, including `direct_api_coverage.c` calling all 31 public APIs, 30 independently compiled public C headers, and one C++ aggregate-header/link check. Test compatibility preincludes undefine `NDEBUG`, so existing `assert` checks remain active in Release. The direct call inventory is not a claim of exhaustive oracle quality for every API. Original root headers and module artifacts remain preserved under `tests/`; module-only tests are not all registered.

Local integration checks also passed: installed `find_package(Sensorium)`, `add_subdirectory()`, C++ header/link integration, the C99 quick-start example, and whole-archive symbol inspection. The exact result is documented in `docs/AUDIT.md` after final checks.
