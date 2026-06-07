# M10 — Interrupts, concurrency, `atomic`, races, lock-free ring buffers

> **Goal:** Understand interrupts (ISRs) — the heartbeat of embedded — and the concurrency
> bugs they create. Learn `volatile` vs `std::atomic` vs locks, what a data race is, and how
> to build the lock-free single-producer/single-consumer ring buffer that ISRs use to hand
> data to your main loop.

An **interrupt** is the hardware saying "stop what you're doing and run *this* now" — a timer
tick, a byte arriving, a sensor ready. The handler (ISR) runs *between* your main-loop
instructions, sharing memory with it. That shared memory is where the bugs live.

---

## 1. Interrupts and ISRs

```
  main loop running ...
        │   <-- hardware event fires (e.g. UART byte received)
        ▼
  ISR runs (pre-empts main), does minimal work, returns
        │
        ▼
  main loop resumes exactly where it left off
```

An **ISR (Interrupt Service Routine)** is a function the hardware calls on an event. Rules
drilled into every embedded dev:

- **Keep ISRs short.** Do the minimum (grab the byte, set a flag, push to a queue) and return.
  Long ISRs delay everything else and wreck real-time behavior (m13).
- **No blocking, no allocation, no `printf` in an ISR.** Anything slow or that could wait is
  forbidden.
- **The ISR shares memory with main.** A variable both touch is a concurrency hazard — even on
  a single core, because the ISR can interrupt main *mid-operation*.

> **`>> COMPREHENSIVE`** — Vector tables map each interrupt to its handler (the `.isr_vector`
> from m09's linker script). Interrupt priorities/nesting, enabling/disabling interrupts
> (`__disable_irq()`), and the "bottom half" pattern (ISR defers work to the main loop) are
> next-level topics. On multi-core flight systems you also get true parallelism, not just
> preemption — even more reason to get the synchronization right.

---

## 2. The data race

A **data race**: two contexts access the same memory, at least one writes, with no
synchronization. Result = undefined behavior. The classic embedded version:

```cpp
uint32_t g_counter = 0;            // shared between ISR and main

void Isr()        { g_counter++;  } // ISR increments on each event
void MainLoop()   { use(g_counter);}
```

`g_counter++` is **not atomic** — it's read, add, write (3 steps). If the ISR fires in the
middle of main doing the same, you lose an update or read a torn value. Even a 32-bit read can
"tear" on some buses. This is the #1 embedded concurrency bug.

---

## 3. `volatile` is NOT the fix (the most common misconception)

New embedded devs reach for `volatile` here. **`volatile` does not make operations atomic and
provides no ordering guarantees between accesses to *different* variables.** It only forces the
compiler to actually do each access (no caching/eliding — vital for MMIO, m08/m09). A
`volatile uint32_t counter; counter++;` is still a non-atomic read-modify-write — still racy.

| Tool | Gives you | Use for |
|------|-----------|---------|
| `volatile` | "really do this memory access" (no optimization) | MMIO registers; a flag set in ISR, read in main (single writer) |
| `std::atomic<T>` | atomic read/modify/write **and** memory ordering | counters/flags shared read-write across ISR & main |
| disabling interrupts / lock | mutual exclusion over a multi-step critical section | updating several related variables together |

---

## 4. `std::atomic` — the right tool for shared scalars

```cpp
#include <atomic>
std::atomic<uint32_t> g_counter{0};

void Isr()      { g_counter.fetch_add(1, std::memory_order_relaxed); }  // atomic ++
void MainLoop() { uint32_t c = g_counter.load(std::memory_order_relaxed); use(c); }
```

`fetch_add` is a single indivisible operation — no torn updates. `load`/`store` are atomic.
The `memory_order` argument controls *ordering* relative to other memory ops (advanced; for a
lone counter, `relaxed` is fine; when an atomic flag "publishes" other data, you need
`release`/`acquire`).

For the common "ISR sets a flag, main checks and clears it" pattern, `std::atomic<bool>` (or a
careful single-writer `volatile`) is the clean answer.

> **`>> COMPREHENSIVE`** — Memory ordering (`relaxed`/`acquire`/`release`/`seq_cst`) is the deep
> end — it governs how the compiler/CPU may reorder memory operations around the atomic. The
> acquire/release pair is how you safely publish a buffer of data via a single atomic index
> (exactly what the ring buffer below relies on). Also: `std::atomic::is_lock_free()` — on tiny
> MCUs some atomics use locks; flight code checks. And critical sections via interrupt-disable
> must be *short* (disabling interrupts hurts real-time latency).

---

## 5. The lock-free SPSC ring buffer — the workhorse pattern

The canonical way an ISR hands data to the main loop: a **single-producer, single-consumer
(SPSC) ring buffer**. One side (ISR) only pushes; the other (main) only pops. With exactly one
producer and one consumer, you can make it **lock-free** using atomic head/tail indices — no
disabling interrupts, no locks, bounded timing. Perfect FSW.

The trick vs m06's ring buffer: instead of a shared `count_` (which both sides would write —
racy), the producer owns `tail_` and the consumer owns `head_`, each published via an
**atomic**. Each side only *writes* its own index and only *reads* the other's.

`example/` implements and tests exactly this.

---

## 6. Worked example (host-simulated concurrency)

You can't fire a real ISR on your laptop, so `example/` simulates the producer/consumer split
with two threads (`std::thread`) hammering a lock-free SPSC ring buffer — the same data-race
conditions an ISR+main create, made reproducible on host. It demonstrates:
- a **broken** counter (plain `++` from two threads → wrong total), and
- a **correct** `std::atomic` counter, and
- the lock-free SPSC ring buffer passing data with no lost/duplicated items.

```bash
cd m10_interrupts_concurrency
bazel run  //example:race_demo
bazel test //example:spsc_test
```

> Note: real ISRs aren't threads, but the *memory hazards* are the same; threads are how we
> make them testable on a laptop (the m15 host-test philosophy again).

---

## 7. Your exercise

`exercise/` has you implement `SpscQueue<T, N>` — the lock-free single-producer/single-consumer
ring buffer using `std::atomic` head/tail indices. Tests run a producer thread and a consumer
thread and verify every item arrives exactly once, in order, with none lost. Details in
`exercise/README.md`. Reference in `solution/`.

This is *the* embedded concurrency data structure — get it right and you understand ISR↔main
handoff.

---

## Checklist before m11

- [ ] I can explain what an ISR is and the rules for writing one (short, no block/alloc/printf).
- [ ] I can define a data race and spot the `counter++` bug.
- [ ] I can explain why `volatile` does NOT fix a race, and what it IS for.
- [ ] I can use `std::atomic` for a shared counter/flag.
- [ ] I understand the SPSC lock-free ring buffer (producer owns tail, consumer owns head).
- [ ] I built and tested a lock-free SPSC queue.
