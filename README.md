# FSW Engineer Bootcamp — C++ / Bazel

A hands-on tutorial suite to take you from **zero embedded experience** (Java background,
beginner C) to **productive flight software (FSW) engineer**.

Built for someone in their **first week**. Every module is a separate, self-contained Bazel
project: a **worked example you read**, then an **exercise you write yourself**.

---

## How this suite is structured

Each module lives in its own directory with its own Bazel build. They do **not** share a
workspace — this keeps each one isolated and easy to reason about. Inside each module:

```
mXX_topic/
  README.md          <- read this FIRST. The lesson.
  MODULE.bazel       <- Bazel module definition (deps live here)
  BUILD.bazel        <- build targets
  example/           <- worked example. Read it, build it, run it.
  exercise/          <- YOUR turn. Files have TODO markers. Fill them in.
  solution/          <- (where present) reference answer. Peek only after trying.
```

Every README has two layers:
- **Core (balanced)** — what you need now. Read top-to-bottom.
- **`>> COMPREHENSIVE`** call-out boxes — deeper rabbit holes to revisit later. Skip on
  first pass; come back when you want mastery.

---

## The FSW lens

This is **flight software** — code that flies on spacecraft/aircraft. It is *safety-critical*
and *hard real-time*. Throughout, you'll see these themes hammered repeatedly:

1. **Determinism over cleverness.** Same inputs → same timing, every time.
2. **No surprise allocation.** Heap is often banned after init. Memory is static/pooled.
3. **No exceptions, often no RTTI.** Failure handled via explicit return codes / status.
4. **Everything is testable on the host.** You test on your laptop before it touches hardware.
5. **The code will be reviewed line-by-line** against a standard (NASA/JPL, MISRA).

Where a "normal" C++ tutorial says "just use `std::vector` / throw an exception / `new` it,"
this suite stops and says *"...but on flight software, here's why you don't."*

---

## Curriculum map

### Phase 0 — Toolchain
- **m00_bazel** — Bazel from scratch. Targets, build, run, test. Why FSW uses it.

### Phase 1 — C++ (thorough)
- **m01_cpp_model** — Compilation model. Headers, translation units, the linker. C++ vs Java/C.
- **m02_memory** — Stack vs heap, pointers, references, `const`. What Java hid from you.
- **m03_raii** — RAII & ownership. The single most important C++ idea.
- **m04_classes** — Classes deep: ctors, rule of 0/3/5, copy vs move.
- **m05_smart_pointers** — `unique_ptr`/`shared_ptr` — and why FSW bans the heap.
- **m06_templates_stl** — Templates, generic programming, STL. Which parts FSW avoids.
- **m07_error_handling** — Error codes vs exceptions vs `expected`. FSW = no exceptions.

### Phase 2 — Embedded core
- **m08_bits_and_types** — Fixed-width ints, bit manipulation, `volatile`, endianness, packing.
- **m09_mmio_and_build** — Memory-mapped I/O, no-OS build, linker scripts, startup code.
- **m10_interrupts_concurrency** — ISRs, `atomic`, races, lock-free ring buffers.
- **m11_static_memory** — Memory pools, fixed arrays, no `malloc`, stack sizing.
- **m12_fixed_point_math** — Fixed-point, no-FPU concerns, numerical safety.

### Phase 3 — FSW-specific
- **m13_realtime** — Determinism, WCET, scheduling, jitter.
- **m14_state_machines** — State machines, command/telemetry, fault handling.
- **m15_testing** — Unit tests, mocking hardware, host-vs-target, QEMU simulation.
- **m16_standards** — NASA/JPL & MISRA rules, flight code review.

---

## Prerequisites (already verified on your machine)

| Tool | Found | Purpose |
|------|-------|---------|
| `bazel` | 9.1.1 | build system |
| `clang++` | Apple clang 21 | C++ compiler |
| `qemu-system-arm` | yes | simulate embedded targets (Phase 2-3) |

No dev board needed — everything runs on your laptop (native C++ or QEMU sim).

---

## How to work through it

1. `cd m00_bazel` (start at the beginning even though it's "just build tooling" — FSW
   teams live in their build system).
2. Read `README.md` fully.
3. Read + build + run `example/`.
4. Open `exercise/`, do the TODOs.
5. Build & test your exercise. Get it green.
6. Ask me to review your code, or move on.

Order matters in Phase 0-1 (each builds on the last). Phase 2-3 modules are more
independent — but don't skip ahead until C++ feels comfortable.

Start now:

```bash
cd m00_bazel && cat README.md
```
