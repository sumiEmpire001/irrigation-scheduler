# C++ sensor freshness guard

The existing Python simulation and C++ moisture hysteresis controller remain intact. `IrrigationSampleGuard.h` is an independent watchdog gate that should be checked before honoring any pump request.

- A valid sensor sample refreshes the timestamp.
- Missing/invalid samples latch the guard into a pump-denied state.
- No sample or a stale sample denies pump permission.
- Unsigned elapsed arithmetic handles one 32-bit Arduino `millis()` rollover.
- Maximum accepted timeout is 2^31-1 ms to keep elapsed comparisons unambiguous.

Call `record(millis(), sample_is_valid)` after each sensor acquisition, then require `pump_permitted(millis())` before any downstream actuator request. A failed check must leave the pump OFF. This software gate is not an independent hardware interlock: use a separately wired dry-run/overflow cutoff, fused motor driver, normally-off relay and suitable isolation. GPIO must never drive a pump directly. Uno uses 32-bit unsigned `millis()`; classic ESP32 also exposes a 32-bit Arduino `millis()` value. No physical hardware has been validated.
