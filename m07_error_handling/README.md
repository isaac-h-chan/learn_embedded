# M07 — Error handling: codes vs exceptions vs `expected` (FSW = no exceptions)

> **Goal:** Handle failure the way flight software does — *explicitly and deterministically*,
> without exceptions. Understand why exceptions are usually banned in FSW, and master the
> patterns that replace them: status codes, `std::optional`, and result/`expected` types.

In Java, exceptions are the default error mechanism and you throw freely. **Most flight
software bans exceptions outright.** This module is about *why*, and what you do instead. It's
the most "FSW-culture" of the C++ modules.

---

## 1. Why FSW bans exceptions

Exceptions are convenient but carry properties safety-critical code can't accept:

1. **Nondeterministic timing.** Throwing unwinds the stack, running destructors along the way;
   the cost is hard to bound. Hard-real-time code needs bounded WCET (m13). "Throwing is
   slow and variable" is disqualifying on a control loop.
2. **Hidden control flow.** *Any* call might throw, so *any* line might be an exit point. That
   makes the code hard to analyze and review — and review/analyzability is the whole game in
   FSW (m16). Explicit returns make every exit visible.
3. **Code size & runtime support.** Exception handling needs unwind tables and runtime
   machinery — memory and complexity you may not have on a small target, and which complicates
   certification.
4. **Standards forbid it.** JPL/NASA C++ guidance and many MISRA-aligned standards prohibit
   exceptions (compiled with `-fno-exceptions`). If the compiler flag bans them, `throw` won't
   even build.

So the rule on most flight code: **no `throw`, no `try`/`catch`.** Errors are *values you
return and the caller must handle.*

> **`>> COMPREHENSIVE`** — Builds often pass `-fno-exceptions -fno-rtti` (also dropping
> `dynamic_cast`/`typeid`). This shrinks the binary and removes nondeterministic paths.
> Consequence: STL bits that throw (`vector::at`, `std::stoi`, `make_shared` on OOM) are off
> the table or must be used in non-throwing ways — another reason FSW curates the STL (m06).

---

## 2. Pattern A — status/error codes (the C and classic-C++ way)

Return a status; pass results out via out-parameters (m02). Caller **must** check.

```cpp
enum class Status { kOk, kOutOfRange, kNullArg, kDivideByZero };

Status SafeDivide(int a, int b, int* out) {
  if (out == nullptr) return Status::kNullArg;
  if (b == 0)        return Status::kDivideByZero;
  *out = a / b;
  return Status::kOk;
}

// caller:
int q = 0;
if (SafeDivide(10, 2, &q) != Status::kOk) { /* handle */ }
```

- Use a strongly-typed `enum class` for statuses (not bare ints / magic numbers).
- Make checking hard to forget: many FSW codebases mark such functions `[[nodiscard]]` so the
  compiler *warns* if you ignore the returned status.

```cpp
[[nodiscard]] Status DoThing();   // ignoring the return value -> compiler warning
```

This is verbose but **completely explicit and deterministic** — exactly what review and
real-time want.

---

## 3. Pattern B — `std::optional<T>` for "value or nothing"

When failure just means "no value" (not a rich error), `std::optional<T>` is clean and
allocation-free:

```cpp
#include <optional>

std::optional<int> ParsePositive(int raw) {
  if (raw <= 0) return std::nullopt;   // "nothing"
  return raw;                          // "a value"
}

if (auto v = ParsePositive(x)) {       // has_value()?
  use(*v);                             // dereference to get the int
}
```

`optional` holds the value *inline* (no heap), so it's FSW-friendly. Use it when the only
failure information you need is "present or absent."

---

## 4. Pattern C — a result / `expected<T, E>` type ("value OR error")

When you want a value *or* a reason for failure in one return, use a result type:
`std::expected<T, E>` (C++23) — or, before C++23 / on your team's toolchain, a hand-rolled
`Result<T, E>` or an in-house `StatusOr<T>` (this pattern is everywhere — Abseil's
`absl::StatusOr`, NASA fprime's status returns, etc.).

```cpp
// Conceptually:
Result<int, Status> SafeDivide(int a, int b) {
  if (b == 0) return Err(Status::kDivideByZero);
  return Ok(a / b);
}

auto r = SafeDivide(10, 2);
if (r.ok()) use(r.value()); else handle(r.error());
```

You get exception-like "value or error" ergonomics with **zero hidden control flow and no
heap** — the failure is a return value the caller can't accidentally skip. This module's
exercise has you build a small `Result<T, E>` so the pattern is concrete.

> **`>> COMPREHENSIVE`** — `std::expected<T,E>` (C++23) is the standardized version; its monadic
> helpers (`and_then`, `transform`, `or_else`) chain fallible operations cleanly without
> nesting. If your toolchain predates C++23 you'll use a team type. Worth reading: Abseil's
> `StatusOr` design and the "errors are values" philosophy (also central to Go and Rust).
> Whatever the name, the shape is identical: a tagged union of "value" or "error," returned
> by value.

---

## 5. Choosing

| Situation | Use |
|-----------|-----|
| Can't fail meaningfully | just return the value |
| Fail = "no value," no detail needed | `std::optional<T>` |
| Need a status but no value (void-ish op) | `enum class Status` return (`[[nodiscard]]`) |
| Need value *or* a reason | `Result<T,E>` / `std::expected<T,E>` / `StatusOr<T>` |
| **Never (in flight code)** | exceptions |

And always: **assert your invariants.** FSW uses assertions liberally to catch "this must
never happen" conditions early; in flight builds an assert typically triggers a controlled
fault response (m14) rather than aborting. (We treat fault handling properly in m14.)

---

## 6. Worked example

`example/` implements all three patterns over the same tiny domain (a "parse + validate a
command code" task) so you can compare them side by side, plus a `[[nodiscard]]` demo.

```bash
cd m07_error_handling
bazel run  //example:errors_demo
bazel test //example:errors_test
```

Note: the *library* targets here build with `-fno-exceptions` (via `copts` in `BUILD.bazel`) —
proving the FSW code is exception-free. (The test binary links GoogleTest, which itself uses
exceptions, so we don't force the flag on the whole module — a realistic split: flight code is
`-fno-exceptions`, host test tooling needn't be.) Try adding a `throw` in `commands.cc` and
watch that library fail to compile.

---

## 7. Your exercise

`exercise/` has you implement a generic `Result<T, E>` type (the Pattern C workhorse) and a
couple of fallible functions that return it. No heap, no exceptions. Tests cover ok/err
construction, value/error access, and that you never need a `throw`. Details in
`exercise/README.md`. Reference in `solution/`.

---

## Checklist before Phase 2

- [ ] I can explain (4 reasons) why FSW bans exceptions.
- [ ] I can write and check an `enum class Status` return, and use `[[nodiscard]]`.
- [ ] I can use `std::optional<T>` for "value or nothing."
- [ ] I understand `Result<T,E>` / `std::expected` and can build a basic one.
- [ ] I can pick the right pattern for a given failure mode.
- [ ] I know the module compiled with `-fno-exceptions` and what that implies.

---

🎉 **That's the C++ phase.** You now have the language fundamentals FSW relies on. Phase 2
(m08+) turns to the embedded machine itself — bits, registers, interrupts, static memory —
applying everything here. The modules there are scaffolded with READMEs to guide you; ask me
to flesh any of them out fully when you reach it.
