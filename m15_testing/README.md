# M15 — Testing: unit tests, mocking hardware, host vs target, QEMU

> **Goal:** Test flight software *thoroughly on your laptop* before it ever touches hardware.
> Master GoogleTest, dependency injection for mocking hardware, the host-vs-target split, and
> where QEMU fits. Testing isn't an afterthought in FSW — you often can't debug on orbit, so
> the ground testing *is* the safety net.

You've been writing GoogleTest tests since m00. This module makes testing the *subject*: the
patterns that let you exercise hardware-facing flight code without hardware, and the levels of
testing FSW relies on.

---

## 1. Why host testing is the heart of FSW quality

You can't attach a debugger to a spacecraft. Bugs found after launch may be unfixable or
mission-ending. So FSW culture pushes *enormous* testing effort to the ground, and as early as
possible — most of it as **fast unit tests on the host (your laptop)**, the same x86/ARM build
you've been running. The discipline that makes this possible: **write flight logic so it can
run on the host** (you saw this in m09 — same driver, mock register block).

Levels (fast/cheap → slow/realistic):
1. **Unit tests (host)** — one class/function, mocked dependencies. Milliseconds. Run on every
   change. *Where most bugs are caught.*
2. **Integration tests (host)** — components together.
3. **Software-in-the-loop / simulation** — flight code against a simulated vehicle/environment.
4. **Processor-in-the-loop (QEMU / target board)** — the actual cross-compiled binary on the
   real (or emulated) CPU. Catches target-specific bugs.
5. **Hardware-in-the-loop** — real flight hardware. Slow, scarce, late.

You live in level 1 daily. The others exist; the skill is pushing as much coverage as possible
down to level 1.

---

## 2. GoogleTest essentials (the parts you'll use constantly)

```cpp
TEST(SuiteName, CaseName) {            // a test case
  EXPECT_EQ(a, b);      // non-fatal: reports + continues
  ASSERT_EQ(a, b);      // fatal: reports + aborts this test (use when later lines depend on it)
  EXPECT_TRUE(x); EXPECT_FALSE(x);
  EXPECT_NEAR(a, b, tol);  EXPECT_DOUBLE_EQ(a, b);   // floats (m12)
}

class MyFixture : public ::testing::Test {   // shared setup/teardown
 protected:
  void SetUp() override { /* runs before each TEST_F */ }
  Thing thing_;          // fresh per test
};
TEST_F(MyFixture, DoesThing) { /* use thing_ */ }
```

Good test habits for FSW: **test the boundaries** (min, max, just-outside — m07's range tests),
**test the failure paths** (rejections, faults — not just happy path), and for an FSM **cover
every state×event** (m14). Aim for the *behavior contract*, not the implementation.

> **`>> COMPREHENSIVE`** — Parameterized tests (`TEST_P` — run one test over many inputs, great
> for boundary tables), death tests, `EXPECT_THAT` + matchers, and **coverage** (`--collect_code_coverage`
> in Bazel; FSW standards often mandate a coverage target like MC/DC for critical code).
> Property-based and fuzz testing for parsers/protocols. Test *what the code must do*, and keep
> tests fast so they run constantly.

---

## 3. Mocking hardware via dependency injection

The core technique for testing hardware-facing code: **don't hardcode the dependency — inject
it behind an interface.** Then in tests, inject a fake.

```cpp
// An abstract interface for "the clock" (or sensor, or register block).
class IClock {
 public:
  virtual ~IClock() = default;
  virtual uint32_t NowMs() const = 0;
};

// Production code depends on the INTERFACE, not a concrete clock.
class Timeout {
 public:
  Timeout(IClock& clock, uint32_t deadline_ms) : clock_(clock), deadline_(deadline_ms) {}
  bool Expired() const { return clock_.NowMs() >= deadline_; }
 private:
  IClock& clock_;
  uint32_t deadline_;
};

// In tests, a FAKE clock you control — no real time, fully deterministic.
class FakeClock : public IClock {
 public:
  uint32_t NowMs() const override { return now_; }
  void Set(uint32_t t) { now_ = t; }
 private:
  uint32_t now_ = 0;
};
```

Now `Timeout` is testable instantly: set the fake clock, check `Expired()`. No waiting, no
hardware, deterministic. The same pattern mocks sensors, register blocks (m09's `GpioRegs*`
injection was exactly this), buses — anything hardware.

> **`>> COMPREHENSIVE`** — GoogleMock (`gmock`) auto-generates mocks from an interface with
> `MOCK_METHOD`, and lets you set expectations (`EXPECT_CALL(mock, Read()).WillOnce(Return(5))`)
> — powerful for verifying *interactions*. Trade-off: virtual interfaces add a vtable/indirect
> call (tiny cost, sometimes avoided in the hottest flight paths via templates instead). On
> embedded, "seams" for testing are a deliberate design choice — inject hardware access so the
> logic above it is host-testable. Many FSW frameworks build this in.

---

## 4. Host vs target, and QEMU

- **Host build** (what you've run all course): native compiler, runs on your laptop, fast unit
  tests. Catches logic bugs.
- **Target build** (m09): cross-compiled for the flight CPU. Catches target-specific issues —
  word size, endianness, alignment, timing, compiler quirks, the actual register behavior.
- **QEMU** emulates the target CPU on your laptop, so you can run the *cross-compiled binary*
  without the physical board — bridging levels 1 and 5. You have `qemu-system-arm` installed;
  a full bare-metal QEMU run needs a cross toolchain + linker script (m09) + a target image,
  which is a larger setup than this module builds. The concept: **run flight binaries on an
  emulated chip in CI**, catching target bugs early and reproducibly.

> **`>> COMPREHENSIVE`** — Renode is a popular alternative that emulates whole boards
> (peripherals, multiple chips) — excellent for FSW SIL/PIL. CI pipelines run host unit tests
> on every commit and QEMU/Renode target tests on a schedule. Keeping the *same source* green
> on both host and target is the discipline that makes this work — which loops back to why
> every module here kept the code host-buildable.

---

## 5. Worked example

`example/` implements the `IClock`/`Timeout`/`FakeClock` pattern above plus a `SensorMonitor`
that reads an injected `ISensor` and raises a fault flag when readings leave a band — tested
entirely with fake hardware. It demonstrates fixtures, boundary tests, and interaction via
injection.

```bash
cd m15_testing
bazel test //example:monitor_test
```

(There's no demo binary — testing *is* the deliverable here. Read the tests as the spec.)

---

## 6. Your exercise

`exercise/` gives you a `Watchdog` that must be "petted" before a deadline or it trips — and an
`IClock` to inject. You implement `Watchdog` (pet resets the deadline; `Check()` trips if the
injected clock passed the deadline) AND write the tests using a `FakeClock` to drive time
deterministically. (Yes — you write tests this time; that's the skill.) A reference set is in
`solution/`. Details in `exercise/README.md`.

---

## Checklist before m16

- [ ] I can explain why FSW front-loads testing to fast host unit tests, and the test levels.
- [ ] I can write GoogleTest cases + fixtures and test boundaries AND failure paths.
- [ ] I can inject a dependency behind an interface and substitute a fake in tests.
- [ ] I can mock a clock/sensor/register block to test hardware-facing logic on the host.
- [ ] I understand host vs target builds and where QEMU/Renode fit.
