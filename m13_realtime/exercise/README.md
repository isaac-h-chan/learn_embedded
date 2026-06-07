# Exercise — implement the `CyclicScheduler`

Build the deterministic bare-metal scheduler: register periodic tasks, run them when due.

## Files
```
exercise/
  scheduler.h        <- skeleton with TODOs. Header-only.
  scheduler_test.cc  <- given. Make pass.
  BUILD.bazel        <- complete.
```

## Implement (in scheduler.h)
`class CyclicScheduler` with a fixed task table (`kMaxTasks = 8`):
1. `bool Add(TaskFn fn, void* ctx, unsigned period)` — store {fn, ctx, period}; return false if
   table full OR period == 0.
2. `void Tick()` — increment an internal tick counter; for each registered task in registration
   order, if `tick_ % period == 0`, call `fn(ctx)`.
3. `unsigned tick() const` — current tick count.

`TaskFn` is `void (*)(void*)` — a plain function pointer (FSW avoids `std::function`).

## Specs the tests enforce
- A period-1 task runs every tick; a period-3 task runs on ticks 3,6,9.
- Tasks run in registration order (deterministic).
- `Add` with period 0 returns false; the 9th `Add` (table full) returns false.

## Run
```bash
cd m13_realtime
bazel test //exercise:scheduler_test
```

Reference in `solution/`. (This is the runtime backbone every other FSW module plugs into.)
