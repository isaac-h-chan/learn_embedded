#include "exercise/file_handle_sim.h"
#include "gtest/gtest.h"
namespace {
TEST(FileHandleSim, OpensAndClosesBalanced) {
  EXPECT_EQ(exercise::FileHandleSim::OpenCount(), 0);
  {
    exercise::FileHandleSim f(1);
    EXPECT_EQ(exercise::FileHandleSim::OpenCount(), 1);
    {
      exercise::FileHandleSim g(2);
      EXPECT_EQ(exercise::FileHandleSim::OpenCount(), 2);
    }
    EXPECT_EQ(exercise::FileHandleSim::OpenCount(), 1);  // g closed
  }
  EXPECT_EQ(exercise::FileHandleSim::OpenCount(), 0);    // f closed
}
TEST(FileHandleSim, IdStored) {
  exercise::FileHandleSim f(42);
  EXPECT_EQ(f.id(), 42);
}
}  // namespace
