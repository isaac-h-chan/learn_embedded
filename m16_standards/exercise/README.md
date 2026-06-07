# Exercise — be the flight reviewer: clean up `risky.cc`

`risky.cc` works (the test passes) but violates several Power-of-10 / good-practice rules.
Your job: fix the violations WITHOUT changing the behavior — keep the test green. This is the
real flight-review workflow.

## Files
```
exercise/
  risky.h        <- declarations.
  risky.cc       <- WORKS but violates rules. Fix these.
  risky_test.cc  <- given. Pins the behavior. Keep it passing.
  BUILD.bazel    <- complete.
```

## Functions
- `int SumFirstN(const int* data, int n)` — sum the first n elements.
- `int FindIndex(const int* data, int n, int target)` — index of target, or -1 if absent.

## Violations to find and fix (each maps to a Power-of-10 / good-practice rule)
1. **Unbounded / unsafe loop** in `FindIndex`: it uses `while (true)` and relies on finding the
   target — if `target` is absent it reads out of bounds (UB). → bound the loop by `n`, return
   -1 if not found. (Rule 2: bounded loops; no out-of-bounds.)
2. **Uninitialized variable**: `sum` in `SumFirstN` is declared without initialization. →
   initialize it. (Rule 5/UB: no uninitialized reads.)
3. **Unchecked/implicit signedness & no input guard**: `n` is `int` and negative `n` isn't
   guarded; the loop index mixing can misbehave. → guard `n <= 0`. (Rule 7 / numerical safety.)
4. **Magic number**: `FindIndex` returns a bare `-1` sentinel and uses a magic `1000` cap. →
   use a named constant for "not found"; remove the arbitrary cap. (Rule 8 / readability.)
5. **Unnecessary global**: a file-scope `g_last_sum` global is written but not needed. →
   remove it. (Rule 6: smallest scope; minimize globals.)

(The header/comments mark each spot with `// VIOLATION:`.)

## Run
```bash
cd m16_standards
bazel test //exercise:risky_test
```
The starting `risky.cc` **fails** the "absent target" case — the unbounded loop reads out of
bounds instead of returning `kNotFound` (that OOB read is violation #1; it may crash or return
garbage, which is exactly why the rule exists). Fixing the violations also makes the test pass.
Behavior contract = what the test asserts; you make the code both correct and flight-worthy.
Compare to `solution/` (a cleaned version) when done.
