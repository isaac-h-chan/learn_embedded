# M12 — Fixed-point math, no-FPU concerns, numerical safety

> **Goal:** Do fractional arithmetic safely on hardware that may lack (or distrust) floating
> point. Understand fixed-point representation, integer-overflow hazards, and the numerical-
> safety habits flight software demands.

Some flight CPUs have no FPU (floating-point unit), or the FPU is slow / not certified / not
deterministic enough. Control loops and signal processing still need fractions. The answer is
**fixed-point**: do fractional math using integers. Even where floats are allowed, the
integer-overflow and precision concerns here are core FSW numerical hygiene.

---

## 1. Why not just use `float`/`double`?

- **No FPU** → float ops are emulated in software: slow and variable-timing (bad for WCET, m13).
- **Determinism/portability** → float rounding can differ subtly; some standards restrict
  floats for analyzability.
- **Certification** → integer math is easier to reason about and prove bounds on.

So: where it matters, represent fractions as scaled integers.

---

## 2. Fixed-point: integers that mean fractions

Pick a number of **fractional bits** `F`. A value `v` stored as integer `x` means `x / 2^F`.
This is "Qm.f" format. Example: **Q16.16** in a 32-bit int — 16 integer bits, 16 fractional.

```cpp
constexpr int kF = 16;
constexpr int32_t kOne = 1 << kF;       // the integer that represents 1.0

int32_t ToFixed(double d) { return static_cast<int32_t>(d * kOne); }  // (host/init only)
double  ToDouble(int32_t x) { return static_cast<double>(x) / kOne; }
```

- **Add/subtract:** just add/subtract the integers (same scale). `a + b`.
- **Multiply:** the scales multiply, so you get `2^(2F)` — shift back down by `F`. Use a
  **wider** intermediate to avoid overflow:
  ```cpp
  int32_t MulFixed(int32_t a, int32_t b) {
    return static_cast<int32_t>((static_cast<int64_t>(a) * b) >> kF);  // 64-bit intermediate!
  }
  ```
- **Divide:** shift the numerator up by `F` first (in a wider type), then divide:
  ```cpp
  int32_t DivFixed(int32_t a, int32_t b) {
    return static_cast<int32_t>((static_cast<int64_t>(a) << kF) / b);
  }
  ```

The recurring lesson: **multiply/divide need a wider intermediate** or they overflow. This is
the heart of fixed-point.

> **`>> COMPREHENSIVE`** — Choosing Q-format is a range-vs-precision tradeoff (more fractional
> bits = finer steps but smaller max magnitude). Rounding (add half an LSB before shifting),
> saturation on overflow instead of wrap, and CORDIC / lookup-table approaches to trig/sqrt in
> fixed point. Libraries like `fpm` (header-only C++ fixed-point) exist; many FSW teams roll
> their own typed `Fixed<int32_t, 16>` class with operator overloads. We build a small one in
> the exercise.

---

## 3. Integer overflow — undefined and dangerous

- **Signed overflow is undefined behavior** in C++ — the optimizer may assume it never happens,
  producing surprising results. Never rely on signed wraparound.
- **Unsigned overflow wraps** (well-defined modulo 2^N) — sometimes useful (counters), often a
  bug (a subtraction going "negative" becomes a huge positive).
- **Mixed signed/unsigned comparisons** silently convert and bite you:
  `if (signed_x < unsigned_y)` can compare wrong. `-Wall -Wextra` warns; FSW builds `-Werror`.

Safe habits: use a **wider type** for intermediates, **check ranges** before narrowing, prefer
**explicit casts** so conversions are visible, and consider **saturating** operations (clamp at
the type's max/min) instead of wrapping for physical quantities.

```cpp
// saturating add (won't wrap a sensor value around): 
int32_t SatAdd(int32_t a, int32_t b) {
  int64_t s = static_cast<int64_t>(a) + b;
  if (s > INT32_MAX) return INT32_MAX;
  if (s < INT32_MIN) return INT32_MIN;
  return static_cast<int32_t>(s);
}
```

---

## 4. Numerical-safety habits (FSW)

- **Never divide without checking the divisor** (m07's `kDivideByZero`). Div-by-zero is a fault.
- **Bound every value** to a physical range; clamp/saturate (m00's `Clamp`) sensor inputs.
- **Avoid `==` on floats**; compare with a tolerance (you saw `EXPECT_DOUBLE_EQ` handle this).
- **Watch unit consistency** — a units mix-up (the Mars Climate Orbiter lost to lbf-vs-newton)
  is a classic, catastrophic FSW bug. Encode units in types where you can.

> **`>> COMPREHENSIVE`** — Strongly-typed units libraries (`std::chrono` for time; `mp-units`
> for physical quantities) catch unit/dimension errors at compile time — increasingly used in
> serious FSW. Also: interval/range analysis tools that prove a variable can't overflow given
> its inputs.

---

## 5. Worked example

`example/fixed.{h,cc}` implements Q16.16 fixed-point (`FromInt`, `Mul`, `Div`, `ToDouble`) with
the wider-intermediate technique, plus a `SatAdd`. Host-tested against expected values.

```bash
cd m12_fixed_point_math
bazel run  //example:fixed_demo
bazel test //example:fixed_test
```

Watch how `Mul` uses `int64_t` internally — remove the cast (mentally) and you'd overflow on
values above ~256. That's the whole lesson in one line.

---

## 6. Your exercise

`exercise/` has you implement a `Fixed` Q16.16 type with `Add`, `Sub`, `Mul`, `Div`, conversion
to/from int, and a saturating add — using wider intermediates correctly. Tests check arithmetic
results within fixed-point tolerance, a div-by-zero guard (return a sentinel, no UB), and that
saturation clamps instead of wrapping. Details in `exercise/README.md`. Reference in `solution/`.

---

## Checklist before m13

- [ ] I can explain why FSW may avoid floating point and what fixed-point is (x / 2^F).
- [ ] I can add, multiply (with wider intermediate + shift), and divide fixed-point values.
- [ ] I know signed overflow is UB and unsigned wraps; I use wider types for intermediates.
- [ ] I can write a saturating operation that clamps instead of wrapping.
- [ ] I check divisors, bound values, and never `==` floats.
