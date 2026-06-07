#include "solution/sequencer.h"
namespace solution {
void DeploymentSequencer::Post(Event e) {
  switch (state_) {
    case State::kIdle:      if (e == Event::kArm)           state_ = State::kArmed;     break;
    case State::kArmed:     if (e == Event::kStartDeploy)   state_ = State::kDeploying; break;
    case State::kDeploying:
      if (e == Event::kDeployComplete) state_ = State::kDeployed;
      else if (e == Event::kTimeout)   state_ = State::kFault;
      break;
    case State::kDeployed:  break;
    case State::kFault:     break;
  }
}
CmdResult DeploymentSequencer::Arm() {
  if (state_ != State::kIdle) return CmdResult::kRejectedBadMode;
  Post(Event::kArm);
  return CmdResult::kAccepted;
}
CmdResult DeploymentSequencer::Deploy() {
  if (state_ != State::kArmed) return CmdResult::kRejectedBadMode;
  Post(Event::kStartDeploy);
  return CmdResult::kAccepted;
}
}  // namespace solution
