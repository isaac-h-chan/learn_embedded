// greeter_test.cc — yet another translation unit, linked against greeter.o.

#include "example/greeter.h"

#include "gtest/gtest.h"

namespace {

TEST(GreeterTest, GreetingContainsName) {
  const std::string g = example::Greeting("Ada");
  EXPECT_NE(g.find("Ada"), std::string::npos);  // name appears somewhere in the string
}

TEST(GreeterTest, CountVowelsBasic) {
  EXPECT_EQ(example::CountVowels(""), 0);
  EXPECT_EQ(example::CountVowels("xyz"), 0);
  EXPECT_EQ(example::CountVowels("aeiou"), 5);
  EXPECT_EQ(example::CountVowels("Flight"), 1);  // 'i'
}

}  // namespace
