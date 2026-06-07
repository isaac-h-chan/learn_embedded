#include "example/scoped_resource.h"
#include "gtest/gtest.h"
namespace {
TEST(ScopedResource, BalancedAcrossScope) {
  EXPECT_EQ(example::ScopedResource::LiveCount(), 0);
  {
    example::ScopedResource a(1);
    example::ScopedResource b(2);
    EXPECT_EQ(example::ScopedResource::LiveCount(), 2);
  }
  EXPECT_EQ(example::ScopedResource::LiveCount(), 0);  // all released
}
}  // namespace
