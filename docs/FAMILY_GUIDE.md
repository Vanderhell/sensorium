# Functional guide

Sensorium organizes sensor and measurement primitives into six cohesive groups:

- **ADC/DAC and analog front ends:** ADC-code scaling, DAC ramp limiting, bridge calculations, parallel resistance, dead-time conversion, and NTC divider compensation.
- **Thermistor calibration:** Beta-model temperature conversion, monotone lookup tables, table inversion/validation, resistance recovery and ADC-code interpolation.
- **Environmental estimates:** absolute humidity, pressure altitude and dry-air sound speed estimates. Their approximation domains are documented per API.
- **Motion and motor feedback:** IMU axis swap/sign transform and Hall code/transition validation.
- **Signal and fault state:** peak hold/decay, RSSI min/max hold, last-valid-value state, three-sensor fault isolation and majority voting.
- **Battery state:** linear voltage-to-SOC estimate and caller-owned coulomb-count state.

All public symbols use the `sensorium_` namespace. See the [API reference](API_REFERENCE.md) for input domains, integer scales, rounding and failure behavior.
