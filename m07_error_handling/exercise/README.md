# Exercise — build a `Result<T, E>` type

Implement the Pattern-C workhorse: a value-or-error return type. No heap, no exceptions.

## Files
```
exercise/
  result.h        <- Result<T,E> template skeleton with TODOs. Header-only.
  parse.h / parse.cc <- two fallible functions that return Result. parse.cc has TODOs.
  result_test.cc  <- given. Make pass.
  BUILD.bazel     <- complete (libs use -fno-exceptions; test links gtest).
```

## Part 1 — `Result<T, E>` (in `result.h`)
A type holding **either** a value of type `T` **or** an error of type `E`:
- `static Result Ok(const T& value)` — make a success result.
- `static Result Err(const E& error)` — make an error result.
- `bool ok() const` — true if it holds a value.
- `const T& value() const` — the value (only valid when `ok()`).
- `const E& error() const` — the error (only valid when `!ok()`).

Simplest correct storage: a `bool ok_;`, a `T value_;`, and an `E error_;` (don't worry about
the union-based space optimization that `std::expected` does — clarity first). Make the
constructor private; force construction through `Ok`/`Err`.

## Part 2 — fallible functions (in `parse.cc`)
Implement two functions returning `Result<int, Status>`:
- `ParseCommandCode(int raw)` — Ok(raw) if raw in [1,100], else Err(kCodeTooLow / kCodeTooHigh).
- `Divide(int a, int b)` — Ok(a/b), or Err(kDivideByZero) if b==0.

(`Status` enum is provided in `parse.h`.)

## Specs the tests enforce
- `Ok(x).ok()` is true and `.value()` returns x.
- `Err(e).ok()` is false and `.error()` returns e.
- `ParseCommandCode` / `Divide` return the right Ok/Err for boundary inputs.
- No `throw` anywhere (libs compile with `-fno-exceptions`).

## Run
```bash
cd m07_error_handling
bazel test //exercise:result_test
```

## Hints
- Template: `template <typename T, typename E> class Result { ... };`
- A private ctor + static `Ok`/`Err` factory functions is the cleanest API.
- `T value_;` and `E error_;` both present is fine here — simple and no heap.

Reference in `solution/`.
