# irrigation-scheduler

A deterministic soil-moisture irrigation simulation with start/stop hysteresis, dry-tank interlock, maximum continuous runtime and cooldown. The Python simulation is preserved.

## Rollover-safe Arduino timebase

`MillisRolloverClock.h` converts wrapping 32-bit Arduino `millis()` samples into monotonic elapsed seconds using unsigned subtraction and a 64-bit accumulator. It replaces the demo's previous `millis()/1000.0` timestamp, which moved backwards after the approximately 49.7-day millis rollover and caused the controller to reject future samples.

Call `tick(millis())` at least once per 2^31 milliseconds; a longer gap is ambiguous. The clock handles one ordinary 32-bit wrap between samples. It is a timebase helper, not a real-time clock and does not survive reboot.

## Arduino / ESP32 demo

The existing demo uses a potentiometer for simulated moisture, a tank-available switch, and an LED as a pump-request indicator only. Uno A0/D7/D8; classic ESP32 GPIO34/4/18. No GPIO drives a pump. Use a normally-safe hardware relay arrangement, independent dry-run/overflow interlocks, a separate maximum-run timer and emergency stop for any physical system.

## Tests

```sh
python -m unittest discover -s tests -v
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

The new tests cover millis rollover and monotonic accumulation. Host tests and firmware compilation do not constitute physical hardware verification. The scheduler still accepts floating-point seconds; the example uses the new monotonic clock to supply them.
