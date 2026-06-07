#include "solution/file_handle_sim.h"
#include "gtest/gtest.h"
namespace {
TEST(FileHandleSim, OpensAndClosesBalanced) {
  EXPECT_EQ(solution::FileHandleSim::OpenCount(), 0);
  {
    solution::FileHandleSim f(1);
    EXPECT_EQ(solution::FileHandleSim::OpenCount(), 1);
    {
      solution::FileHandleSim g(2);
      EXPECT_EQ(solution::FileHandleSim::OpenCount(), 2);
    }
    EXPECT_EQ(solution::FileHandleSim::OpenCount(), 1);
  }
  EXPECT_EQ(solution::FileHandleSim::OpenCount(), 0);
}
TEST(FileHandleSim, IdStored) {
  solution::FileHandleSim f(42);
  EXPECT_EQ(f.id(), 42);
}
}  // namespace
