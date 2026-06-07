#include "example/mode_manager.h"
namespace example {

void ModeManager::Post(Event e) {
  switch (mode_) {
    case Mode::kBoot:    if (e == Event::kInitDone)     mode_ = Mode::kSafe;    break;
    case Mode::kSafe:    if (e == Event::kGoNominal)    mode_ = Mode::kNominal; break;
    case Mode::kNominal: if (e == Event::kFaultDetected)mode_ = Mode::kFault;   break;
    case Mode::kFault:   if (e == Event::kRecover)      mode_ = Mode::kSafe;    break;
  }
}

CmdResult ModeManager::CommandGoNominal() {
  if (mode_ != Mode::kSafe) { ++rejected_; return CmdResult::kRejectedBadMode; }
  Post(Event::kGoNominal);
  ++accepted_;
  return CmdResult::kAccepted;
}

void ModeManager::CheckBattery(int millivolts, int lo, int hi) {
  if (millivolts < lo || millivolts > hi) {
    fault_flags_ |= kFaultBattery;     // isolate (record which fault)
    Post(Event::kFaultDetected);       // respond (-> Fault)
  }
}

Telemetry ModeManager::BuildTelemetry() const {
  return Telemetry{static_cast<uint8_t>(mode_), accepted_, rejected_, fault_flags_};
}

}  // namespace example
