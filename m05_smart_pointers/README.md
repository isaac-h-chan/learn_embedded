# M05 — Smart pointers, and why FSW bans the heap

> **Goal:** Use `std::unique_ptr` and `std::shared_ptr` correctly, understand them as
> RAII-for-pointers (everything from m03/m04, prebuilt), and understand *why flight software
> usually avoids the heap entirely* — so you know when these tools apply and when they don't.

You spent m03–m04 building RAII ownership by hand (`IntBox`, `Buffer`, `OwnedArray`). Smart
pointers are the standard library's versions of exactly that work — correct, tested, free.

---

## 1. `std::unique_ptr` — single ownership, zero overhead

`unique_ptr<T>` owns a heap object and deletes it automatically when the `unique_ptr` goes out
of scope. It is m04's "move-only, owns one resource" type, generalized.

```cpp
#include <memory>

std::unique_ptr<int> p = std::make_unique<int>(42);  // allocate; p owns it
std::printf("%d\n", *p);          // dereference like a raw pointer
// ... no delete needed ...
// when p's scope ends -> the int is freed. Automatically. Once.
```

Key properties:
- **Single owner.** It is **move-only**: you can `std::move` it (transfer ownership) but
  **cannot copy** it (copying is `= delete`d — two owners would double-free). Same rule you
  hand-built in m04.
- **No runtime overhead.** A `unique_ptr` is the size of a raw pointer; the auto-delete costs
  nothing at runtime. "Zero-cost abstraction."
- **Always use `std::make_unique<T>(...)`** to create them — never `new` directly.

Transferring ownership reads beautifully:
```cpp
std::unique_ptr<Sensor> s = std::make_unique<Sensor>();
Register(std::move(s));   // ownership moves into Register; s is now empty. Explicit. Safe.
```

> **Why this replaces raw `new`/`delete`:** every leak/double-free/dangling bug from m02's
> table is gone *by construction*. There's no `delete` to forget, no second owner to double-
> free. This is why modern C++ style (and the parts of FSW that DO use the heap) say "never
> write raw `new`/`delete`; use `make_unique`."

---

## 2. `std::shared_ptr` — shared ownership (use sparingly)

`shared_ptr<T>` lets **multiple** owners share one object. It keeps a **reference count**; the
object is freed when the last `shared_ptr` dies.

```cpp
auto a = std::make_shared<Config>();   // refcount = 1
auto b = a;                            // COPY allowed; refcount = 2
// object freed when BOTH a and b are gone (refcount hits 0)
```

Costs you must know:
- An extra heap allocation (the control block with the count) and **atomic** increments/
  decrements on every copy — not free, and the atomics matter for real-time timing.
- **Cycles leak:** two `shared_ptr`s pointing at each other never reach refcount 0. Break
  cycles with `std::weak_ptr` (a non-owning observer).

**Guidance:** reach for `unique_ptr` by default. Use `shared_ptr` only when ownership is
*genuinely* shared and you can't express it as one owner + borrowers. In FSW it's rare —
shared mutable state + nondeterministic free timing is exactly what safety-critical code
avoids.

> **`>> COMPREHENSIVE`** — `weak_ptr` (observe without owning, check `.lock()` before use),
> custom deleters (run arbitrary cleanup — e.g. `unique_ptr<FILE, decltype(&fclose)>` to RAII
> a C API), `unique_ptr<T[]>` for arrays, and `enable_shared_from_this`. Also: `shared_ptr`'s
> control block and the difference between `make_shared` (one allocation) and
> `shared_ptr(new T)` (two). Later reading; not needed to be productive.

---

## 3. The big one: why FSW often bans the heap entirely

Everything above is great C++ — but a lot of flight software **forbids dynamic allocation
after initialization**, sometimes entirely. The reasons are exactly the FSW themes:

1. **Nondeterministic timing.** `new`/`malloc` walk a free list; allocation time varies and
   isn't bounded. Hard-real-time code needs *bounded* worst-case timing (WCET, m13). An
   allocation that "usually" takes 1µs but sometimes 50µs can blow a deadline.

2. **Fragmentation → unpredictable failure.** Over a long mission, repeated alloc/free
   fragments the heap until a request fails *even though total free memory is enough*. A
   spacecraft can't tolerate "out of memory" mid-maneuver. Static allocation can't fragment.

3. **No graceful "out of memory."** On a desktop, allocation failure throws/returns null and
   you recover. On a spacecraft there's nowhere to recover *to*. Better to prove at build/init
   time that all memory needed exists, and never ask again.

4. **Analyzability & certification.** Standards (NASA/JPL Rule 3, MISRA, DO-178C practice)
   favor or mandate static memory so the entire memory map is known and bounded ahead of time
   and can be reviewed/proven.

**So what do you use instead?** (Full treatment in **m11**.)
- **Stack** and **static/global** storage — fixed at build time.
- **Allocate-once-at-init**: do any needed `make_unique` during startup, then never again.
- **Object pools / fixed-capacity containers** — preallocated slabs you hand out and return,
  with bounded, constant-time behavior.

> **The mental model to carry forward:** smart pointers are the *right* tool whenever you do
> use the heap (host-side tools, tests, ground software, init-time setup). For the
> flight-critical hot path, the answer is usually "no heap at all — preallocated static
> memory." Knowing *both* — and which context you're in — is the FSW skill.

---

## 4. Worked example

`example/` shows:
- `unique_ptr` ownership + move transfer (with a logging type so you watch the auto-delete),
- why copying a `unique_ptr` won't compile (a commented-out line — uncomment to see the
  error),
- a `shared_ptr` refcount demo.

```bash
cd m05_smart_pointers
bazel run  //example:smartptr_demo
bazel test //example:registry_test
```

`registry_test` covers a `SensorRegistry` that takes ownership of sensors via
`unique_ptr` — the realistic pattern for "init-time allocation, single owner."

---

## 5. Your exercise

`exercise/` has you implement a `WidgetRegistry` that **owns** `Widget`s via
`unique_ptr`, supports adding (taking ownership through `std::move`), looking up by id
(returning a **non-owning** raw pointer — a borrow), and reports count. Destroying the
registry must destroy all widgets exactly once (a logging counter verifies it). Details in
`exercise/README.md`. Reference in `solution/`.

This cements: owner holds `unique_ptr`; callers borrow via raw `T*`; ownership transfers via
`std::move`.

---

## Checklist before m06

- [ ] I use `std::make_unique` instead of raw `new`.
- [ ] I know `unique_ptr` is move-only and why (single owner, no double-free).
- [ ] I can transfer ownership with `std::move`.
- [ ] I know `shared_ptr` costs (atomics, control block, cycles) and use it sparingly.
- [ ] I can explain the 4 reasons FSW bans the heap after init.
- [ ] I know what FSW uses instead (stack, static, init-time alloc, pools) — preview of m11.
- [ ] I can express "owner vs borrower" with `unique_ptr` (own) and `T*`/`const&` (borrow).
