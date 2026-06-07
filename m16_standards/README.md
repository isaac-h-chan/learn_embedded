# M16 — Coding standards (NASA/JPL, MISRA), code review, flight review

> **Goal:** Know the coding standards flight software is held to — the **JPL "Power of 10"**,
> MISRA C++, NASA rules — and what a *flight code review* actually looks for. This is the
> culture layer: the rules that turn "working C++" into "code allowed to fly."

Everything in this course has been quietly preparing you for this module. The restrictions —
no heap, no exceptions, fixed loops, explicit FSMs, total test coverage — aren't arbitrary;
they're codified in standards your code is reviewed against. Here they are, named.

---

## 1. The JPL "Power of 10" rules

Gerard Holzmann's 10 rules for safety-critical code (NASA/JPL). Compact, brutal, effective.
You've already met most of them implicitly:

1. **Simple control flow** — no `goto`, `setjmp/longjmp`, or recursion. (Recursion → unbounded
   stack/WCET, m11/m13.)
2. **Bounded loops** — every loop has a fixed, provable upper bound. (WCET, m13.) No
   `while (!done)` without a guaranteed exit.
3. **No dynamic memory after initialization** — no `malloc`/`new` once running. (m05, m11.)
4. **Short functions** — a function fits on one page (~60 lines). One thing, reviewable at a
   glance.
5. **Assertions** — assert liberally (≥2 per function avg); check pre/postconditions and
   invariants. (m07's "assert your invariants.") In flight, a failed assert → controlled fault
   (m14), not silent corruption.
6. **Smallest scope** — declare data at the tightest scope; minimize globals. (m02/m04 `const`,
   locals over globals.)
7. **Check return values** — check *every* non-void return (or explicitly `(void)` cast to
   show you meant to ignore it). (`[[nodiscard]]`, m07.)
8. **Limited preprocessor** — macros only for simple constants/guards; no token-pasting
   trickery. (Prefer `constexpr`/`enum` over `#define`.)
9. **Restricted pointers** — limit pointer use; no more than one level of dereference; no
   function pointers where avoidable; clear ownership. (m02/m03/m05 ownership discipline.)
10. **Compile clean, all warnings on** — build with all warnings enabled (`-Wall -Wextra`) and
    treat them as errors (`-Werror`); run static analyzers; zero warnings. (Your `.bazelrc` had
    `-Werror` ready to uncomment.)

> Read each rule against the code you've written this course — you'll see you were already
> following most of them. That was the point.

---

## 2. MISRA C++ and other standards

- **MISRA C++** — a large rule set (originally automotive, widely used in aerospace/medical)
  enforced by static-analysis tools. Bans/limits undefined-behavior-prone constructs, implicit
  conversions, certain casts, etc. Rules are categorized *required* / *advisory*, with a
  documented **deviation** process when you must break one (with justification + sign-off).
- **AUTOSAR C++14 / MISRA C++:2023** — modern merged guidance for C++ in safety-critical
  systems.
- **NASA NPR 7150.2 / institutional coding standards** — process + per-center C/C++ standards.
- **DO-178C** (airborne) / **ECSS** (European space) — *process* standards (how you develop,
  verify, document) that drive coding-standard adoption and coverage requirements (e.g. MC/DC
  structural coverage for the most critical level).

You won't memorize MISRA — tools flag violations and your team has a configured rule set. The
skill is knowing the *shape*: implicit conversions, UB, unchecked returns, uninitialized data,
and ambiguous ownership are what gets flagged.

> **`>> COMPREHENSIVE`** — Static analyzers: Coverity, Klocwork, clang-tidy (with MISRA/cert
> checks), cppcheck, Polyspace (proves absence of certain runtime errors). The **deviation
> record** culture — when and how you justify breaking a rule — is real engineering process.
> Worth reading: the actual JPL C standard and "Power of 10" paper; MISRA example rules.

---

## 3. What a flight code review looks for

Beyond "does it work," reviewers check (you should self-review against this list):

- **Correctness under all inputs** — including malformed/out-of-range (m07/m14 reject paths).
  "What happens if this is negative / null / max?"
- **No undefined behavior** — overflow (m12), uninitialized reads (m02), out-of-bounds, aliasing.
- **Bounded resources** — no unbounded loops/recursion; static memory; stack within budget
  (m11/m13).
- **Determinism** — no heap/exceptions on the hot path; bounded WCET (m13).
- **Error handling** — every fallible call's result checked; failures lead to a *defined* safe
  response, never a crash (m07/m14 FDIR).
- **Testability & tests** — is it host-testable? Are boundary + failure paths covered (m15)?
- **Readability** — short functions, clear names, `const`-correctness, comments on *why* not
  *what*; matches the team style guide.
- **Traceability** — does it implement the requirement it claims to, and only that?

A good habit: **review your own diff against this list before sending it.** That's how you go
from "first-week" to "trusted with flight code."

> **`>> COMPREHENSIVE`** — Review process: small diffs, checklists, two-reviewer rules for
> critical modules, linked requirements/tickets, and sign-off records for audit. Pair this with
> your `bazel test //...` + static analysis gate in CI so machine-checkable rules never reach a
> human reviewer. The human review then focuses on intent and design.

---

## 4. Exercise — be the reviewer

`exercise/` contains `risky.cc/.h`: a small module that *works* but violates several Power-of-10
/ good-practice rules (unbounded loop, unchecked return, uninitialized variable, signed
overflow risk, magic numbers, an unnecessary global). A test pins the *intended behavior*. Your
job: **fix the violations while keeping the test green** — the real flight-review workflow.
`exercise/README.md` lists what to find. A cleaned-up reference is in `solution/`.

```bash
cd m16_standards
bazel test //exercise:risky_test     # passes even before cleanup — behavior is the contract
```

The point isn't new behavior; it's making working code *flight-worthy*. That's the job.

---

## 5. Course wrap-up

You've gone from zero to: building with Bazel; writing modern C++ with correct memory/ownership;
working at the bit/register level; handling interrupts and concurrency safely; living without
the heap; doing deterministic math; structuring flight software as scheduled, explicit state
machines with fault handling; testing it all on the host; and reviewing it against flight
standards.

**Where to go next from here:**
- Re-read each module's `>> COMPREHENSIVE` boxes — they're your depth roadmap.
- Find your team's: coding standard, container library (ETL/fprime/in-house), build/toolchain
  setup, and FSW framework (cFS, F´, or proprietary). Map each onto the concepts here.
- Re-run every module's tests; redo the exercises from scratch without peeking.

You're set up for most everything. Welcome to flight software. 🚀

---

## Checklist (final)

- [ ] I can recite the gist of the Power-of-10 rules and connect each to a course module.
- [ ] I know what MISRA C++ / DO-178C / ECSS are for (and that tools enforce them).
- [ ] I can self-review a diff against the flight-review checklist.
- [ ] I can spot common violations (unbounded loop, unchecked return, uninit data, UB, globals).
- [ ] I know my next steps: my team's standard, containers, toolchain, and framework.
