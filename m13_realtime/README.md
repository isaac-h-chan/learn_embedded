# M13 — Real-time: determinism, WCET, scheduling, jitter

> **Goal:** Understand what "real-time" actually means (it's about *deadlines*, not *speed*),
> the vocabulary — WCET, jitter, scheduling, priority — and why every earlier module kept
> harping on "deterministic." This is the conceptual core of flight software.

A flight control loop that computes the *right* answer *too late* has failed just as surely as
if it computed the wrong answer. **Real-time = correctness includes timing.** That single idea
reframes everything you've learned.

---

## 1. Real-time ≠ fast. Real-time = on time, every time.

- **Hard real-time:** missing a deadline is a *failure* (possibly catastrophic). Attitude
  control, engine timing. Most flight-critical FSW is hard real-time.
- **Soft real-time:** missing a deadline degrades quality but isn't catastrophic (a dropped
  telemetry frame).

The goal isn't minimum average latency — it's a **guaranteed bounded worst case**. A function
that's usually 1µs but occasionally 1ms is *worse* for hard real-time than one that's always
50µs. **Predictability beats raw speed.** Now you see why earlier modules banned the heap
(variable alloc time), exceptions (variable unwind), and recursion (unbounded depth): each
introduces *timing nondeterminism*.

---

## 2. WCET — Worst-Case Execution Time

**WCET** is the maximum time a piece of code can take, over *all* inputs and states. Hard
real-time scheduling needs an upper bound on every task's execution time to *prove* deadlines
are met. Things that wreck WCET analyzability (and thus are restricted in FSW):

- heap allocation (variable), exceptions (variable unwinding),
- unbounded loops / recursion (data-dependent iteration count),
- cache effects, branch misprediction, DMA contention (hardware-level variability),
- blocking on locks of unknown duration.

The FSW style — fixed loops with known bounds, static memory, no exceptions — is *designed to
make WCET computable*. That's the through-line of this whole course.

> **`>> COMPREHENSIVE`** — WCET is found by static analysis tools (aiT, etc.) and/or measurement
> with margin. Loop bounds must be provable (`for i in 0..N` with constant N, not `while
> (!done)`). The JPL "Power of 10" rules (m16) — fixed loop bounds, no recursion, no dynamic
> memory after init — exist largely to keep WCET analyzable. Caches and pipelines make modern
> CPUs hard to bound; some flight systems disable caches or use scratchpad RAM for determinism.

---

## 3. Scheduling: how tasks share the CPU

Flight software runs multiple periodic activities (read sensors at 100Hz, run control at 50Hz,
send telemetry at 1Hz). Two dominant models:

- **Cyclic executive (bare-metal favorite):** a fixed, repeating time-sliced schedule — a big
  loop driven by a timer that runs task A, then B, then C, in a planned sequence. Utterly
  deterministic and easy to analyze; rigid to change. Very common in simple FSW.
- **Priority-based preemptive (RTOS):** tasks have priorities; the scheduler always runs the
  highest-priority ready task, preempting lower ones. Flexible; needs care (priority inversion,
  §4). Provided by FreeRTOS / VxWorks / RTEMS.

A **rate-monotonic** assignment (shorter period → higher priority) is a classic, analyzable
priority scheme with provable schedulability bounds.

> **`>> COMPREHENSIVE`** — Rate-monotonic analysis (the ~69% utilization bound), earliest-
> deadline-first, time/space partitioning (ARINC 653 in avionics — tasks get guaranteed time
> windows and can't interfere), and the watchdog timer (hardware that resets the system if the
> main loop stops petting it — a last-line determinism guard). cFS/F´ structure FSW as
> scheduled components.

---

## 4. Jitter and priority inversion

- **Jitter:** variation in *when* a periodic task actually runs vs its ideal period. A 100Hz
  task ideally runs every 10ms exactly; real systems drift ±some µs. Control loops are
  sensitive to jitter — it looks like noise in the system. Minimize by keeping ISRs short
  (m10), avoiding long critical sections, and bounding higher-priority work.
- **Priority inversion:** a high-priority task blocks waiting for a resource held by a
  low-priority task, which itself gets preempted by a medium task — so the high-priority task
  waits indirectly on the medium one. Famously hit the **Mars Pathfinder** (its watchdog kept
  resetting the lander). Fixed with **priority inheritance** (the low task temporarily inherits
  the high task's priority while holding the resource).

These are the failure modes that make preemptive scheduling subtle — and why deterministic,
lock-light designs (atomics over locks, m10; short critical sections) are favored.

---

## 5. Worked example (host simulation)

You can't do true real-time on a multitasking laptop OS, but you *can* model the structure.
`example/` implements a tiny **cyclic-executive simulator**: tasks with periods registered in a
table, a virtual clock that ticks, and a scheduler that runs each task when its period elapses —
exactly the bare-metal main-loop shape. It records execution order so tests can verify the
schedule is deterministic.

```bash
cd m13_realtime
bazel run  //example:scheduler_demo
bazel test //example:scheduler_test
```

This shows the *shape* of a deterministic schedule: same registrations → same execution
sequence, every run. That reproducibility *is* the real-time property, in miniature.

---

## 6. Your exercise

`exercise/` has you implement the `CyclicScheduler`: register tasks with periods, and on each
`Tick()` run every task whose period has elapsed (tick count % period == 0). Tests verify the
right tasks fire on the right ticks and in registration order (deterministic). Details in
`exercise/README.md`. Reference in `solution/`.

---

## Checklist before m14

- [ ] I can explain real-time as "bounded worst case / deadlines," not "fast."
- [ ] I can define WCET and list what makes it un-analyzable (and why FSW bans those).
- [ ] I can contrast a cyclic executive with priority-based preemptive scheduling.
- [ ] I can explain jitter and priority inversion (and priority inheritance as the fix).
- [ ] I see how every prior module's restrictions serve determinism.
