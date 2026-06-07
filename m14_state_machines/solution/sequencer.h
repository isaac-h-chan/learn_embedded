#ifndef M14_SOLUTION_SEQUENCER_H_
#define M14_SOLUTION_SEQUENCER_H_
#include <cstdint>
namespace solution {
enum class State : uint8_t { kIdle, kArmed, kDeploying, kDeployed, kFault };
enum class Event { kArm, kStartDeploy, kDeployComplete, kTimeout };
enum class CmdResult { kAccepted, kRejectedBadMode };
class DeploymentSequencer {
 public:
  State state() const { return state_; }
  void Post(Event e);
  CmdResult Arm();
  CmdResult Deploy();
 private:
  State state_ = State::kIdle;
};
}  // namespace solution
#endif  // M14_SOLUTION_SEQUENCER_H_
