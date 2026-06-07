// mode_manager.h — a small flight mode manager: FSM + commands + fault check + telemetry.
#ifndef M14_EXAMPLE_MODE_MANAGER_H_
#define M14_EXAMPLE_MODE_MANAGER_H_
#include <cstdint>
namespace example {

enum class Mode : uint8_t { kBoot = 0, kSafe = 1, kNominal = 2, kFault = 3 };
enum class Event { kInitDone, kGoNominal, kFaultDetected, kRecover };
enum class CmdResult { kAccepted, kRejectedBadMode };

constexpr uint8_t kFaultBattery = 1u << 0;

struct Telemetry {
  uint8_t  mode;
  uint16_t accepted;
  uint16_t rejected;
  uint8_t  fault_flags;
};

class ModeManager {
 public:
  Mode mode() const { return mode_; }

  // Drive the FSM with an event. Unknown/illegal events leave the mode unchanged.
  void Post(Event e);

  // A "go nominal" command: only legal from Safe. Returns result, updates counters.
  CmdResult CommandGoNominal();

  // Fault check: battery out of [min,max] -> set flag + transition to Fault.
  void CheckBattery(int millivolts, int lo, int hi);

  Telemetry BuildTelemetry() const;

 private:
  Mode mode_ = Mode::kBoot;
  uint16_t accepted_ = 0;
  uint16_t rejected_ = 0;
  uint8_t  fault_flags_ = 0;
};

}  // namespace example
#endif  // M14_EXAMPLE_MODE_MANAGER_H_
