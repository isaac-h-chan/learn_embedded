#include "example/mode_manager.h"
#include "gtest/gtest.h"
namespace {
using namespace example;
TEST(ModeManager, BootToSafeToNominal) {
  ModeManager mm;
  EXPECT_EQ(mm.mode(), Mode::kBoot);
  mm.Post(Event::kInitDone);
  EXPECT_EQ(mm.mode(), Mode::kSafe);
  EXPECT_EQ(mm.CommandGoNominal(), CmdResult::kAccepted);
  EXPECT_EQ(mm.mode(), Mode::kNominal);
}
TEST(ModeManager, GoNominalRejectedOutsideSafe) {
  ModeManager mm;   // in Boot
  EXPECT_EQ(mm.CommandGoNominal(), CmdResult::kRejectedBadMode);
  EXPECT_EQ(mm.mode(), Mode::kBoot);
  EXPECT_EQ(mm.BuildTelemetry().rejected, 1u);
}
TEST(ModeManager, BatteryFaultTrips) {
  ModeManager mm;
  mm.Post(Event::kInitDone);
  mm.CommandGoNominal();            // -> Nominal
  mm.CheckBattery(2000, 3000, 4200);
  EXPECT_EQ(mm.mode(), Mode::kFault);
  EXPECT_EQ(mm.BuildTelemetry().fault_flags & kFaultBattery, kFaultBattery);
}
TEST(ModeManager, BatteryInRangeNoFault) {
  ModeManager mm;
  mm.Post(Event::kInitDone);
  mm.CommandGoNominal();
  mm.CheckBattery(3700, 3000, 4200);
  EXPECT_EQ(mm.mode(), Mode::kNominal);
  EXPECT_EQ(mm.BuildTelemetry().fault_flags, 0u);
}
}  // namespace
