# Exercise — build a RAII `FileHandleSim`

Build an RAII type that simulates owning a file handle. No real files — a static counter
stands in for the OS so tests can verify you open and close in perfect balance.

## Files
```
exercise/
  file_handle_sim.h   <- interface + spec. READ.
  file_handle_sim.cc  <- TODOs: implement ctor/dtor.
  file_handle_sim_test.cc <- given. Make pass.
  BUILD.bazel         <- complete.
```

## What to implement
A class `FileHandleSim` that:
- In its **constructor**: "opens" — increments a global open-count and stores an id.
- In its **destructor**: "closes" — decrements the open-count.
- Exposes `static int OpenCount()` so tests can check balance.
- Exposes `int id() const`.

The point: after any sequence of scopes / early returns, `OpenCount()` must return to 0. If
you forget the dtor logic, the test catches the "leak."

## Run
```bash
cd m03_raii
bazel test //exercise:file_handle_sim_test
```

## Note (foreshadowing m04/m05)
For now, don't worry about copying a `FileHandleSim`. A real RAII handle must *forbid* copying
(or two copies would both "close" the same handle — a double-free). m04 shows how (`= delete`),
and m05's `unique_ptr` does it for you. We keep this exercise simple; the test won't copy.

Reference in `solution/`.
