#include "exercise/sequencer.h"
namespace exercise {

void DeploymentSequencer::Post(Event e) {
  // TODO: implement the transition switch from the README.
}

CmdResult DeploymentSequencer::Arm() {
  // TODO: legal only from kIdle.
  return CmdResult::kRejectedBadMode;
}

CmdResult DeploymentSequencer::Deploy() {
  // TODO: legal only from kArmed.
  return CmdResult::kRejectedBadMode;
}

}  // namespace exercise
