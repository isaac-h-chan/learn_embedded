#include "example/sensor.h"
#include <memory>
#include "gtest/gtest.h"
namespace {
TEST(SensorRegistry, OwnsAndFinds) {
  example::SensorRegistry reg;
  reg.Add(std::make_unique<example::Sensor>(1));
  reg.Add(std::make_unique<example::Sensor>(2));
  EXPECT_EQ(reg.Count(), 2u);
  EXPECT_NE(reg.Find(2), nullptr);
  EXPECT_EQ(reg.Find(2)->id(), 2);
  EXPECT_EQ(reg.Find(999), nullptr);
}
TEST(SensorRegistry, DestroysAllOwned) {
  int before = example::Sensor::LiveCount();
  {
    example::SensorRegistry reg;
    reg.Add(std::make_unique<example::Sensor>(7));
    reg.Add(std::make_unique<example::Sensor>(8));
    EXPECT_EQ(example::Sensor::LiveCount(), before + 2);
  }
  EXPECT_EQ(example::Sensor::LiveCount(), before);  // all freed, no leak
}
}  // namespace
