# Exercise — a `Fixed` Q16.16 type

Wrap fixed-point math in a small class with operator-style methods, using wider intermediates
correctly. This is the typed-`Fixed` pattern many FSW teams use instead of bare floats.

## Files
```
exercise/
  fixed.h        <- Fixed class skeleton + spec. Mostly header; one TODO .cc fn.
  fixed.cc       <- TODO: SatAdd.
  fixed_test.cc  <- given. Make pass.
  BUILD.bazel    <- complete.
```

## The format
Q16.16 in `int32_t raw_`: the real value is `raw_ / 2^16`. `kOne = 1<<16` represents 1.0.

## Implement
On `class Fixed` (raw value `int32_t raw_`):
1. `static Fixed FromInt(int32_t n)` — `raw_ = n << 16`.
2. `static Fixed FromRaw(int32_t raw)` — store raw directly.
3. `double ToDouble() const` — `raw_ / 2^16`.
4. `Fixed Add(Fixed o) const`, `Fixed Sub(Fixed o) const` — add/sub the raws.
5. `Fixed Mul(Fixed o) const` — `(int64(raw_) * o.raw_) >> 16`, back into a Fixed.
6. `Fixed Div(Fixed o) const` — if `o.raw_ == 0` return `FromRaw(0)`; else
   `(int64(raw_) << 16) / o.raw_`.
7. Free function `int32_t SatAdd(int32_t a, int32_t b)` in fixed.cc — saturating int add.

## Specs the tests enforce
- Add/Sub/Mul/Div produce correct values within tolerance.
- Mul of large magnitudes works (wide intermediate).
- Div by zero returns 0 (no crash / UB).
- SatAdd clamps at INT32_MAX/MIN instead of wrapping.

## Run
```bash
cd m12_fixed_point_math
bazel test //exercise:fixed_test
```

Reference in `solution/`.
