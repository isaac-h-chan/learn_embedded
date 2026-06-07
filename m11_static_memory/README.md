# M11 — Static memory: pools, fixed arrays, no `malloc`, stack sizing

> **Goal:** Build the memory patterns flight software actually uses instead of the heap:
> static/preallocated storage, fixed-capacity containers, and object pools. This is the
> practical payoff of "FSW bans the heap" from m05 — here's what you do instead.

m05 told you *why* the heap is banned in flight code (nondeterministic timing, fragmentation,
no graceful OOM, certification). This module is the *how*: memory whose entire footprint is
fixed and known at build time.

---

## 1. The three sources of no-heap memory

1. **Stack** — locals. Fast, auto-cleaned (m02/m03). Limited and you must *bound* its size
   (§4). Default home for short-lived data.
2. **Static / global storage** — `static` or namespace-scope objects. Allocated once, for the
   whole program, in a fixed location (`.data`/`.bss`, m09). Exists before `main` (m09 startup).
3. **Preallocated buffers / pools** — a fixed array you carve up yourself at runtime, with
   bounded, constant-time behavior. The flexible-but-safe middle ground (§3).

The unifying property: **total memory is decided at build time and never grows.** No
`new`/`malloc` on the hot path. You can point at every byte in the memory map and say what it's
for.

---

## 2. Fixed-capacity containers

You already built these — that was the point of m06:
- `std::array<T, N>` — fixed array, no heap.
- Your `Stack<T, N>` and `RingBuffer<T, N>` — capacity baked in, refuse when full instead of
  growing.

The pattern: **choose a worst-case capacity at compile time; refuse (and signal) overflow
rather than allocate.** "What's the max number of pending commands?" → size the queue for that
plus margin; if it ever fills, that's a fault to report (m14), not a reason to `new` more.

> **FSW mindset shift:** on a desktop, "grow as needed" is the default. In flight code, *every*
> buffer has a provable maximum and is sized for it up front. Capacity is a design decision you
> justify, not a runtime accident.

---

## 3. Object pools — reuse fixed slots

When you need to "allocate" and "free" objects dynamically but can't use the heap, use a
**pool**: a fixed array of slots plus a free-list. `Acquire()` hands out a free slot,
`Release()` returns it. Allocation/free are **O(1) and bounded** — no fragmentation possible
(every slot is identical), no heap.

```
pool of N slots:  [used][free][used][free][free]
Acquire() -> returns pointer to a free slot, marks it used (or nullptr if none free)
Release(p) -> marks that slot free again
```

This replaces `make_unique`/`delete` for objects you cycle through (telemetry packets, command
objects, message buffers). The pool itself is one static/preallocated block. This module's
example + exercise build exactly this.

> **`>> COMPREHENSIVE`** — Variants: free-list threaded through the slots themselves (zero
> overhead), generation counters to catch use-after-release, typed pools vs raw byte arenas,
> and placement `new` (`new (slot) T(args)`) to construct an object *in* preallocated storage
> without heap allocation — the bridge between "raw memory" and "real C++ objects" in no-heap
> code. Also: bump/arena allocators for allocate-many-free-all-at-once phases (e.g. per-cycle
> scratch). Real FSW frameworks (fprime, cFS) ship pool/buffer-manager components.

---

## 4. Stack sizing — the silent killer

The stack is finite and on embedded it's *small* (sometimes a few KB) and its size is set in
the linker script (m09). Overflow it and you silently corrupt adjacent memory — a nasty,
nondeterministic flight bug. Rules:

- **No large local arrays.** `int buf[10000];` on a 4KB stack = overflow. Big buffers go in
  static storage or a pool, not on the stack.
- **Bound recursion** — ideally avoid recursion entirely (JPL rules forbid it) since depth (and
  thus stack use) becomes data-dependent and unbounded.
- **Know your worst-case call depth.** Tools compute max stack usage; FSW teams budget it.
- **Watch ISRs** — they push onto the stack too (or a separate one); their usage adds to the
  budget.

> **`>> COMPREHENSIVE`** — Techniques: compiler stack-usage reports (`-fstack-usage`), stack
> painting (fill with a pattern, measure high-water mark at runtime), MPU-guarded stack regions
> that fault on overflow instead of corrupting silently. "How much stack does the worst-case
> path use, and is it < the allocated stack?" is a real review question.

---

## 5. Worked example

`example/pool.{h,cc}` is a fixed-capacity `Pool<T, N>` — preallocated slots, O(1)
acquire/release, no heap, returns `nullptr` when exhausted (refuse, don't grow). It logs nothing
and allocates nothing dynamically. Fully host-tested.

```bash
cd m11_static_memory
bazel run  //example:pool_demo
bazel test //example:pool_test
```

Study how the free-list works and how exhaustion is handled — that "return nullptr / report
fault" instead of "allocate more" is the FSW reflex.

---

## 6. Your exercise

`exercise/` has you implement `PacketPool<N>` — a pool of fixed-size telemetry packet buffers.
`Acquire()` returns a free packet (or nullptr if full), `Release()` returns it, and a counter
tracks how many are in use. Tests verify: acquire up to N, exhaustion returns nullptr, release
makes slots reusable, no double-acquire of the same slot. Details in `exercise/README.md`.
Reference in `solution/`.

---

## Checklist before m12

- [ ] I can name the 3 no-heap memory sources (stack, static, preallocated pool).
- [ ] I size fixed-capacity containers for a justified worst case and refuse overflow.
- [ ] I can implement an O(1) object pool with a free-list and handle exhaustion.
- [ ] I know why large local arrays and recursion are stack hazards.
- [ ] I can articulate the FSW reflex: refuse + report, never grow.
