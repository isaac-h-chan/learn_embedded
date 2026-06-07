#include <cstdio>
#include "example/mode_manager.h"
using namespace example;
static const char* Name(Mode m) {
  switch (m) { case Mode::kBoot: return "Boot"; case Mode::kSafe: return "Safe";
               case Mode::kNominal: return "Nominal"; case Mode::kFault: return "Fault"; }
  return "?";
}
int main() {
  ModeManager mm;
  std::printf("start: %s\n", Name(mm.mode()));
  mm.Post(Event::kInitDone);
  std::printf("after init: %s\n", Name(mm.mode()));
  std::printf("go nominal: %d, mode=%s\n",
              (int)mm.CommandGoNominal(), Name(mm.mode()));
  mm.CheckBattery(2000, 3000, 4200);   // 2.0V < 3.0V min -> fault
  std::printf("after low battery: %s\n", Name(mm.mode()));
  Telemetry t = mm.BuildTelemetry();
  std::printf("telemetry: mode=%u accepted=%u rejected=%u faults=0x%02X\n",
              t.mode, t.accepted, t.rejected, t.fault_flags);
  return 0;
}
