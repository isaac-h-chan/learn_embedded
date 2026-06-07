# M14 — State machines, command/telemetry, fault handling

> **Goal:** Build the structures flight software is *made of*: explicit finite state machines
> (FSMs), command handling, telemetry, and fault detection/response. If m13 was the heartbeat,
> this is the brain — how a spacecraft *decides what to do*.

Almost every flight component is a state machine: a mode manager (Boot → Safe → Nominal →
Fault), a deployment sequencer, a comms protocol. FSW favors **explicit, table-or-switch-driven
FSMs** because they're deterministic, reviewable, and exhaustively testable — every state and
transition is visible.

---

## 1. Finite state machines

An FSM has: a set of **states**, **events** (inputs), and **transitions** (state + event →
new state, possibly with an action). The explicit C++ form:

```cpp
enum class State { kBoot, kSafe, kNominal, kFault };
enum class Event { kInitDone, kGoNominal, kFaultDetected, kRecover };

State Next(State s, Event e) {
  switch (s) {
    case State::kBoot:    return (e == Event::kInitDone)    ? State::kSafe    : s;
    case State::kSafe:    return (e == Event::kGoNominal)   ? State::kNominal : s;
    case State::kNominal: return (e == Event::kFaultDetected)? State::kFault  : s;
    case State::kFault:   return (e == Event::kRecover)     ? State::kSafe    : s;
  }
  return s;  // unknown -> stay (a safe default)
}
```

Why FSW loves this:
- **Every transition is explicit** — reviewers see the entire behavior; nothing is implicit.
- **Deterministic** — same state + event → same next state, always (m13).
- **Exhaustively testable** — finite states × events = finite test matrix; you can cover it
  all (m15).
- **Unexpected events have a defined response** (here: stay put) — no undefined behavior.

> **`>> COMPREHENSIVE`** — Variants: transition *tables* (a 2D array indexed by state×event —
> data-driven, very analyzable), entry/exit actions per state, hierarchical state machines
> (HSMs / statecharts) for complex modes, and codegen from a state-chart model. FSW frameworks
> (cFS, F´) provide FSM/component scaffolding. Guards (conditions on transitions) and actions
> (side effects on transition) extend the basic model — keep them pure/bounded for WCET (m13).

---

## 2. Commands

Ground (or another component) sends **commands** to change behavior. A command handler
validates, then acts — usually by feeding an event into an FSM:

```cpp
enum class CmdResult { kAccepted, kRejectedBadMode, kRejectedBadArg };

CmdResult HandleCommand(State current, Command cmd) {
  // validate the command IS LEGAL IN THE CURRENT STATE before acting
  if (cmd.id == CmdId::kGoNominal && current != State::kSafe)
    return CmdResult::kRejectedBadMode;   // can only go nominal from safe
  // ... apply ...
  return CmdResult::kAccepted;
}
```

Key FSW habits: **validate everything** (range-check args, m07/m12; check the command is
allowed in the current mode), **reject explicitly** with a reason (telemetered back), and
**never trust an input** — a malformed/illegal command must be safely rejected, never crash.

---

## 3. Telemetry

**Telemetry** is the data the system reports out: current state, sensor values, counters,
fault flags. It's how the ground knows what's happening. Practically it's a **struct of
fixed-width fields** (m08) serialized to a byte buffer (m08 endianness) and sent down.

```cpp
struct Telemetry {
  uint8_t  mode;            // current State as a number
  uint16_t command_count;   // commands accepted
  uint16_t reject_count;    // commands rejected
  uint8_t  fault_flags;     // bitfield of active faults (m08 bits)
};
```

Design points: fixed layout, monotonic counters (so the ground detects gaps), and enough state
to diagnose anomalies remotely (you can't plug in a debugger on orbit).

---

## 4. Fault detection and response (FDIR)

**FDIR** = Fault Detection, Isolation, and Recovery — a defining FSW responsibility. The
pattern:

1. **Detect** — check invariants/limits continuously (sensor in range? counter advancing?
   watchdog fed? m13). A failed check = a fault.
2. **Isolate** — record *which* fault (a flag/code), don't let it cascade.
3. **Respond** — transition to a **safe state** that preserves the vehicle: often "**safe
   mode**" — power down nonessentials, point solar panels at the sun, await ground. Better to
   sit safe and wait than to keep flying broken.

```cpp
if (!IsWithinLimits(battery_v, kMin, kMax)) {   // detect (m00's Clamp/limits idea)
  fault_flags |= kFaultBattery;                 // isolate (record)
  state = Next(state, Event::kFaultDetected);   // respond (-> Fault/Safe)
}
```

This ties everything together: limits (m00/m12), bitfields (m08), error values not exceptions
(m07), an FSM (this module), all on a deterministic loop (m13). **This is flight software.**

> **`>> COMPREHENSIVE`** — Redundancy management (failover to backup units), fault trees,
> "safing" sequences, fault monitors with persistence (N-of-M before tripping, to avoid
> reacting to a single glitch), and onboard vs ground-in-the-loop recovery. Real safe-mode
> design is a deep specialty. The watchdog (m13) is the ultimate FDIR backstop.

---

## 5. Worked example

`example/mode_manager.{h,cc}` is a complete little mode manager: a Boot/Safe/Nominal/Fault FSM,
a command handler that validates against the current mode, a fault check that trips to Fault on
an out-of-range input, and a telemetry struct it fills in. Fully host-tested — every transition
and rejection is a test case.

```bash
cd m14_state_machines
bazel run  //example:mode_demo
bazel test //example:mode_test
```

Study how small and explicit it is — and how completely the tests pin down its behavior. That
testability is the payoff of the explicit-FSM style.

---

## 6. Your exercise

`exercise/` has you implement a `DeploymentSequencer` FSM: a multi-step sequence (Idle →
Armed → Deploying → Deployed, with a Fault path) driven by events, with command validation
(can't deploy unless armed) and a fault transition on a timeout event. Tests cover the happy
path, illegal commands per state, and the fault path. Details in `exercise/README.md`.
Reference in `solution/`.

---

## Checklist before m15

- [ ] I can implement an explicit FSM (states, events, transition function) and say why FSW
      prefers them (explicit, deterministic, exhaustively testable, defined default).
- [ ] I validate commands against the current state and reject with a reason.
- [ ] I can lay out a fixed-width telemetry struct with counters and a fault bitfield.
- [ ] I can implement detect→isolate→respond and explain "safe mode."
- [ ] I see how m00/m07/m08/m12/m13 all compose into a flight component here.
