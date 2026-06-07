// sequencer.h — deployment sequencer FSM. Implement Post/Arm/Deploy in sequencer.cc.
#ifndef M14_EXERCISE_SEQUENCER_H_
#define M14_EXERCISE_SEQUENCER_H_
#include <cstdint>
namespace exercise {

enum class State : uint8_t { kIdle, kArmed, kDeploying, kDeployed, kFault };
enum class Event { kArm, kStartDeploy, kDeployComplete, kTimeout };
enum class CmdResult { kAccepted, kRejectedBadMode };

class DeploymentSequencer {
 public:
  State state() const { return state_; }
  void Post(Event e);     // TODO
  CmdResult Arm();        // TODO
  CmdResult Deploy();     // TODO
 private:
  State state_ = State::kIdle;
};

}  // namespace exercise
#endif  // M14_EXERCISE_SEQUENCER_H_
