# Exercise — `DeploymentSequencer` FSM

Implement a deployment sequencer state machine with command validation and a fault path. This
is the deploy-a-solar-panel / release-a-latch pattern, ubiquitous in FSW.

## Files
```
exercise/
  sequencer.h        <- enums + class skeleton + spec. Mostly header.
  sequencer.cc       <- TODOs: Post(), Arm(), Deploy().
  sequencer_test.cc  <- given. Make pass.
  BUILD.bazel        <- complete.
```

## States and transitions
States: `kIdle, kArmed, kDeploying, kDeployed, kFault`.
Events: `kArm, kStartDeploy, kDeployComplete, kTimeout`.

Transition rules (Post(event)):
- `kIdle` + `kArm` → `kArmed`
- `kArmed` + `kStartDeploy` → `kDeploying`
- `kDeploying` + `kDeployComplete` → `kDeployed`
- `kDeploying` + `kTimeout` → `kFault`   (deploy took too long)
- any other event → no change (defined safe default)

Commands (validate against state):
- `Arm()` — only legal from `kIdle`. Posts `kArm`. Returns `kAccepted` / `kRejectedBadMode`.
- `Deploy()` — only legal from `kArmed`. Posts `kStartDeploy`. Returns result.

## Implement (in sequencer.cc)
1. `void Post(Event e)` — the switch-based transition function above.
2. `CmdResult Arm()` — guard state==kIdle, else reject.
3. `CmdResult Deploy()` — guard state==kArmed, else reject.

## Specs the tests enforce
- Happy path: Idle→Arm→Deploy→(kDeployComplete)→Deployed.
- `Deploy()` from Idle is rejected (must arm first); state unchanged.
- `Arm()` from Armed is rejected.
- Timeout during Deploying → Fault.

## Run
```bash
cd m14_state_machines
bazel test //exercise:sequencer_test
```

Reference in `solution/`.
