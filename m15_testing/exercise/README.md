# Exercise — `Watchdog` + write your own tests

This time you implement the class AND write the tests — using an injected fake clock to drive
time deterministically. Writing the tests is the skill m15 teaches.

## Files
```
exercise/
  watchdog.h        <- IClock interface + Watchdog skeleton with TODOs. Header-only.
  watchdog_test.cc  <- mostly EMPTY. YOU write the tests (a FakeClock is provided).
  BUILD.bazel       <- complete.
```

## Part 1 — implement `Watchdog` (in watchdog.h)
A watchdog trips if it isn't "petted" before a deadline.
- Constructor: `Watchdog(const IClock& clock, uint32_t timeout_ms)`.
- `void Pet()` — record "last petted = clock.NowMs()". (Sets the baseline.)
- `bool Tripped() const` — true if `clock.NowMs() - last_pet_ > timeout_ms_`.
- Start "petted" at construction (call the clock once in the ctor, or set last_pet_ = NowMs()).

## Part 2 — write the tests (in watchdog_test.cc)
A `FakeClock` is already provided in the test file. Write tests covering at least:
1. Not tripped immediately after construction.
2. Not tripped just before the timeout (`now = pet_time + timeout`).  ← boundary
3. Tripped after the timeout elapses (`now = pet_time + timeout + 1`).
4. `Pet()` resets the deadline (advance time near-trip, pet, advance again, verify not tripped
   until the NEW deadline).

Use the FakeClock to set time: `clk.Set(t);`. No real waiting.

## Run
```bash
cd m15_testing
bazel test //exercise:watchdog_test
```

A complete reference (impl + tests) is in `solution/`. Try writing your own tests first — the
point is practicing test design, especially the boundary and the Pet-resets-deadline case.
