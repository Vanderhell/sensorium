# Sensorium API reference

All public headers are installed under `include/sensorium/`. Every public function and public type uses the `sensorium_` namespace. Boolean-returning functions return `true` on success and `false` on invalid input, invalid state or unrepresentable output unless the entry describes a different return type. Output-preservation guarantees are stated below; callers must pass readable arrays and writable output objects of the declared extents.

## ADC, DAC and bridge operations

### `sensorium_adc_code_to_mv_i32`

```c
bool sensorium_adc_code_to_mv_i32(uint32_t code, uint32_t full_scale_mv, uint8_t bits, int32_t *millivolts);
```
Converts an unsigned ADC code to millivolts over `[0, full_scale_mv]`. `bits` is 1..32 and `code` must fit the corresponding N-bit range. Scales linearly to full scale using nearest-even rounding. Null output, invalid width/code or an unrepresentable signed result fails without writing.

**Test coverage:** `tests/adc_code_to_mv_differential.c` checks all widths 1..32, representative endpoints and midpoint codes, 100,000 fixed-seed inputs against an exact binary-search quotient oracle, invalid widths/ranges, and output preservation.

### `sensorium_dac_ramp_step_u32`

```c
uint32_t sensorium_dac_ramp_step_u32(uint32_t current, uint32_t target, uint32_t max_step);
```
Moves `current` toward `target` by at most `max_step`, without overshoot. `max_step == 0` returns `current`; all `uint32_t` values are valid. The function has no failure result.

### `sensorium_halfbridge_deadtime_u32`

```c
bool sensorium_halfbridge_deadtime_u32(uint32_t deadtime_ns, uint32_t timer_hz, uint32_t *out_ticks);
```
Converts nanoseconds to timer ticks as `ceil(deadtime_ns * timer_hz / 1,000,000,000)`. Timer frequency must be nonzero. Null output or a result above `UINT32_MAX` fails and preserves output.

### `sensorium_bridge_balance_error_q`

```c
bool sensorium_bridge_balance_error_q(uint16_t r1_ohm, uint16_t r2_ohm, uint16_t r3_ohm, uint16_t r4_ohm, int32_t *balance_q16);
```
Computes the normalized bridge output `R2/(R1+R2) - R3/(R3+R4)` as signed Q16.16. Each 16-bit arm resistance must be nonzero. Rounding is nearest-even. Null output or invalid/unsupported result fails without writing.

**Test coverage:** `tests/bridge_arithmetic_differential.c` exhausts selected resistance boundary tuples and checks 100,000 fixed-seed tuples against an exact binary-search quotient reference, including invalid-input and output-preservation cases.

### `sensorium_bridge_resistance_delta_q`

```c
bool sensorium_bridge_resistance_delta_q(uint16_t nominal_resistance_ohm, uint32_t gauge_factor_q16_16, int16_t strain_microstrain, int32_t *delta_resistance_milliohm);
```
Uses the strain-gauge relation `deltaR_milliohm = Rnom_ohm * GF_Q16.16 * strain_microstrain / 65,536,000`. Nominal resistance and gauge factor must be positive; strain is signed `int16_t`. Rounds nearest-even; returns false without writing when the output does not fit `int32_t`.

**Test coverage:** `tests/bridge_arithmetic_differential.c` checks signed extreme strain, maximum nominal/gauge values, overflow rejection, output preservation and 100,000 fixed-seed full-width tuples against an exact binary-search quotient reference.

### `sensorium_parallel_resistance_u32`

```c
bool sensorium_parallel_resistance_u32(uint32_t resistor_a_ohm, uint32_t resistor_b_ohm, uint32_t *equivalent_ohm);
```
Returns the nearest-even whole-ohm equivalent of two ideal resistors in parallel. A zero resistance produces zero; otherwise the result is representable and no signed arithmetic is used. Null output fails without a write.

## Battery and sensor state

### `sensorium_battery_soc_linear_q`

```c
bool sensorium_battery_soc_linear_q(uint32_t voltage_mv, uint32_t empty_mv, uint32_t full_mv, uint32_t *soc_q16);
```
Maps voltage linearly from `empty_mv` to `full_mv`, clamps below/above the endpoints, and returns unsigned Q16.16 fraction `[0,65536]`. Requires `empty_mv < full_mv`. Interior values use nearest-even rounding. Invalid range or null output fails without writing.

### `sensorium_soc_coulomb_init` / `sensorium_soc_coulomb_step`

```c
bool sensorium_soc_coulomb_init(sensorium_soc_coulomb_state *state, uint32_t initial_soc_q16_percent, uint32_t capacity_mah);
```
Initializes and updates a caller-owned coulomb-count state. SOC is Q16.16 percentage points `[0,100*65536]`; positive current charges. Capacity is nonzero and at most 1,000,000 mAh; current magnitude is at most 1,000,000 mA and each step duration at most 60,000 ms. The state carries fractional charge in its signed remainder. Invalid state/arguments fail; see the header for the exact state layout. Do not share or modify a state concurrently.

### `sensorium_peak_hold_i32`

```c
bool sensorium_peak_hold_i32(int32_t sample, sensorium_peak_hold_i32_state *state);
```
Tracks the greatest absolute sample in caller-owned state until the caller resets it. Magnitude is stored unsigned, so `INT32_MIN` is represented as 2^31. Requires a nonnull initialized state object; failure leaves it unchanged.

### `sensorium_peak_decay_i32`

```c
bool sensorium_peak_decay_i32(int32_t sample, uint32_t decay_per_update, sensorium_peak_decay_i32_state *state);
```
Applies `decay_per_update` to the held unsigned magnitude, floors at zero, then compares the current sample magnitude. `INT32_MIN` is handled as magnitude 2^31. State is caller-owned; null state fails without update.

### `sensorium_rssi_maxhold_i32` / `sensorium_rssi_minhold_i32`

```c
bool sensorium_rssi_maxhold_i32(int32_t sample, int32_t *maximum);
```
Update caller-owned scalar maximum/minimum with one calibrated RSSI sample. Caller seeds the scalar with the first sample. Null pointer fails without a write; otherwise all `int32_t` values are valid.

### `sensorium_sensor_hold_last_valid_i32`

```c
sensorium_sensor_hold_last_valid_i32_result sensorium_sensor_hold_last_valid_i32( sensorium_sensor_hold_last_valid_i32_state *state, bool sample_valid, int32_t sample, int32_t *output);
```
Stores each valid sample in caller-owned state and returns the held value on later invalid samples. Initialize state as `{0,false}`. Returns `SENSORIUM_SENSOR_HOLD_VALUE` when a value is available, `...NO_VALUE` before any valid sample, and `...ERROR` on null pointers. Error/no-value paths preserve output; state and output storage must not overlap.

### `sensorium_sensor_vote_majority_i32`

```c
bool sensorium_sensor_vote_majority_i32(int32_t a, int32_t b, int32_t c, int32_t *out);
```
Returns the value shared by at least two of three signed samples. All-distinct input returns false and preserves output. Null output fails without a write.

### `sensorium_sensor_fault_isolate3_i32`

```c
bool sensorium_sensor_fault_isolate3_i32(int32_t value0, int32_t value1, int32_t value2, uint32_t tolerance, uint8_t *faulty_index);
```
Returns the index of the unpaired sensor only when exactly one of the three pairs differs by no more than `tolerance`. Uses indices 0..2 and widened unsigned differences, including `INT32_MIN`/`INT32_MAX`. Null output or any other pair configuration fails without writing.

### `sensorium_sensor_excitation_comp_q`

```c
bool sensorium_sensor_excitation_comp_q(int32_t sensor_q16_16, int32_t nominal_excitation_q16_16, int32_t actual_excitation_q16_16, int32_t *compensated_q16_16);
```
Compensates a signed Q16.16 sensor value by `nominal_excitation / actual_excitation`, with positive excitation arguments and one nearest-even division. Signed result must fit `int32_t`; null output, nonpositive excitation or overflow fails without writing.

## Motor feedback and IMU transforms

### `sensorium_bldc_hall_validate_u32`

```c
bool sensorium_bldc_hall_validate_u32(uint32_t hall_code);
```
Accepts conventional three-bit Hall codes 001..110 only. Upper bits, 000 and 111 are invalid. Returns a boolean.

### `sensorium_hall_transition_validate_u32`

```c
bool sensorium_hall_transition_validate_u32(uint32_t previous, uint32_t current);
```
Accepts two valid conventional Hall codes if they are unchanged or differ in exactly one bit. Invalid codes or multi-bit transitions return false.

### `sensorium_imu_axis_swap_i32`

```c
bool sensorium_imu_axis_swap_i32(const int32_t input[3], uint8_t axis_a, uint8_t axis_b, int32_t output[3]);
```
Copies a three-element signed vector while swapping indices `axis_a` and `axis_b` (each 0..2). Input and output may alias. Invalid pointers/indices fail without changing output.

### `sensorium_imu_axis_sign_flip_i32`

```c
bool sensorium_imu_axis_sign_flip_i32(const int32_t input[3], uint8_t axis, int32_t output[3]);
```
Copies a three-element signed vector while negating the selected component (axis 0..2). Input and output may alias. Negating `INT32_MIN` is rejected atomically; invalid pointers/axis or that boundary leaves output unchanged.

## Thermistor calibration

### `sensorium_ntc_resistance_from_adc_q`

```c
bool sensorium_ntc_resistance_from_adc_q(uint32_t adc_code, uint32_t adc_full_scale, uint32_t fixed_resistor_ohm, uint32_t *ntc_resistance_ohm);
```
For the divider with fixed resistor to excitation and NTC to ground, computes `Rntc = Rfixed * adc_code / (adc_full_scale - adc_code)` in whole ohms with nearest-even rounding. `adc_full_scale`, fixed resistor and output pointer must be nonzero/non-null; `adc_code < adc_full_scale`. Code zero is valid and returns zero. Overflow and invalid input fail without writing.

### `sensorium_ntc_supply_comp_q`

```c
bool sensorium_ntc_supply_comp_q(uint16_t adc_code, uint16_t adc_full_scale, uint16_t adc_reference_mv, uint16_t divider_supply_mv, uint32_t *divider_ratio_q16);
```
Corrects the ADC divider ratio for differing ADC-reference and divider-supply millivolts. Returns unsigned Q16.16 ratio `[0,65536]`. Full-scale code, both supplies and output must be nonzero; code may equal full scale. Values implying a ratio above one fail without writing.

### `sensorium_ntc_table_validate_q`

```c
bool sensorium_ntc_table_validate_q(const sensorium_ntc_table_point_q *points, uint8_t count);
```
Validates 2..255 nonnull `{resistance_ohm, temperature_q16}` points: resistance is strictly increasing and signed Q16.16 temperature is nonincreasing. Returns false for any invalid table.

### `sensorium_ntc_lookup_temp_q`

```c
bool sensorium_ntc_lookup_temp_q(const sensorium_ntc_temp_point_q *points, uint8_t count, uint32_t resistance_ohm, int32_t *temperature_q16);
```
Piecewise-linear interpolation from a validated monotone resistance-to-temperature table. Resistance strictly increases and temperature is nonincreasing. Clamps outside the endpoint resistance range; interpolation rounds nearest-even. Count is 2..255. Invalid table/pointer fails without writing output.

### `sensorium_ntc_lookup_adc_u32`

```c
bool sensorium_ntc_lookup_adc_u32(const sensorium_ntc_adc_point_u32 *points, uint8_t count, int32_t temperature_q16, uint32_t *adc_code);
```
Interpolates the inverse calibrated temperature-to-ADC table: temperature strictly increases while ADC code does not increase. Clamps outside endpoint temperatures; count is 2..255. Invalid table/pointer fails without changing output.

### `sensorium_ntc_table_inverse_q`

```c
bool sensorium_ntc_table_inverse_q(const sensorium_ntc_inverse_point_q *points, uint8_t count, int32_t temperature_q16, uint32_t *resistance_ohm);
```
Inverts a monotone NTC resistance/temperature table to nearest whole-ohm resistance for a signed Q16.16 Celsius input. Values outside endpoint temperatures clamp to the corresponding endpoint. Exact temperature plateaus choose the lowest-resistance knot. Invalid table or output fails without writing.

### `sensorium_ntc_beta_temperature_q`

```c
bool sensorium_ntc_beta_temperature_q(uint32_t resistance_ohm, uint32_t reference_resistance_ohm, uint32_t beta_kelvin, int32_t *temperature_q16);
```
Computes Celsius Q16.16 from positive whole-ohm resistance, reference resistance and Beta constant using the Beta equation with T0=25?C. Uses C99 `log`, `ceil` and `floor`; result rounding is nearest with half ties away from zero. Invalid/zero parameters, nonpositive reciprocal temperature, or unrepresentable output returns false and preserves output. Results close to a Q16.16 half-way boundary may vary with the platform math library; bit-for-bit cross-libm equivalence is not guaranteed.

## Environmental estimates

### `sensorium_pressure_altitude_hint_q`

```c
bool sensorium_pressure_altitude_hint_q(uint32_t pressure_pa, int32_t *altitude_mm);
```
Interpolates a fixed integer pressure-altitude table for 22,633..101,325 Pa and returns millimetres. Pressure outside that range or null output fails without writing. This is a table-based estimate, not a general atmospheric model.

### `sensorium_humidity_abs_hint_q`

```c
bool sensorium_humidity_abs_hint_q(uint16_t relative_humidity_bp, int16_t temperature_centi_c, uint32_t pressure_pa, uint32_t *absolute_humidity_mg_m3);
```
Estimates absolute humidity in mg/m? with a Buck saturation-vapor-pressure table and integer enhancement correction. Valid inputs: relative humidity 0..10,000 basis points, temperature 0..5,000 centi-?C and pressure 80,000..110,000 Pa. Integer intermediates use nearest-even division. Invalid input/null output fails without writing.

### `sensorium_tof_speed_sound_q`

```c
bool sensorium_tof_speed_sound_q(int32_t temp_centi_c, uint32_t *speed_mm_per_s);
```
Dry-air approximation `speed_mm_per_s = 331000 + 6 * temp_centi_c` for ?4,000..8,500 centi-?C. The result is exact integer arithmetic within that range; invalid temperature/null output fails without writing. The `_q` suffix is historical; output is integer mm/s, not a fractional Q format.

## Ownership, rounding and dependencies

All state and table buffers are caller-owned; the library allocates no memory. Multi-output operations require distinct output pointers as stated by their headers. Integer fixed-point arithmetic is deterministic for a given input and C implementation; the Beta-model function is the exception because it relies on the platform C math library. The static target links standard `libm` on non-MSVC systems for that one operation.
