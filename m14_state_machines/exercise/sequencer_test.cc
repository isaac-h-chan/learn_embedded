#include "exercise/sequencer.h"
#include "gtest/gtest.h"
namespace {
using namespace exercise;
TEST(Sequencer, HappyPath) {
  DeploymentSequencer s;
  EXPECT_EQ(s.state(), State::kIdle);
  EXPECT_EQ(s.Arm(), CmdResult::kAccepted);
  EXPECT_EQ(s.state(), State::kArmed);
  EXPECT_EQ(s.Deploy(), CmdResult::kAccepted);
  EXPECT_EQ(s.state(), State::kDeploying);
  s.Post(Event::kDeployComplete);
  EXPECT_EQ(s.state(), State::kDeployed);
}
TEST(Sequencer, DeployBeforeArmRejected) {
  DeploymentSequencer s;
  EXPECT_EQ(s.Deploy(), CmdResult::kRejectedBadMode);
  EXPECT_EQ(s.state(), State::kIdle);
}
TEST(Sequencer, ArmTwiceRejected) {
  DeploymentSequencer s;
  s.Arm();
  EXPECT_EQ(s.Arm(), CmdResult::kRejectedBadMode);
  EXPECT_EQ(s.state(), State::kArmed);
}
TEST(Sequencer, TimeoutFaults) {
  DeploymentSequencer s;
  s.Arm();
  s.Deploy();
  s.Post(Event::kTimeout);
  EXPECT_EQ(s.state(), State::kFault);
}
}  // namespace
