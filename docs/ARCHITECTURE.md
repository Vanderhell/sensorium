# Architecture and integration

Sensorium has 31 implemented public callable operations in 30 public headers and 30 translation units. Its product CMake target is `Sensorium::Sensorium`, an explicit C99 static library with install/export package support. Tests and examples are opt-in.

Public headers live under `include/sensorium/`; implementation is separated into descriptive C files under `src/`. Shared caller-owned state and calibration table types are declared in the relevant public headers. No heap, operating-system, thread or mutable global-state dependency is introduced.

The NTC Beta model uses standard C99 math functions. CMake links `m` transitively on non-MSVC platforms because the static archive contains that operation; MSVC supplies the functions through its C runtime. Other production operations require no external library.

Historical headers, original test programs, module snapshots and catalogs remain under `tests/` for migration and audit; they are excluded from the installed headers and production target.

## Integration

```cmake
find_package(Sensorium CONFIG REQUIRED)
target_link_libraries(app PRIVATE Sensorium::Sensorium)
```

`add_subdirectory(path/to/sensorium)` exports the same target. Direct integration requires the relevant public header, its matching source file, and `libm` for `ntc_beta_temperature_q.c` where applicable.
