// hello.cc — a cc_binary. The thing `bazel run //example:hello` executes.

#include <cstdio>          // C-style printf. (We discuss iostream-vs-printf in m07/m16;
                           //  FSW often prefers printf-family for predictability.)

#include "example/math.h"  // we can include this because BUILD lists :math in deps.

int main() {
  std::printf("Hello, flight software.\n");
  std::printf("Add(2, 3)          = %d\n", example::Add(2, 3));
  std::printf("Clamp(150, 0, 100) = %d\n", example::Clamp(150, 0, 100));
  return 0;  // 0 = success. Nonzero = failure. This is the program's exit code.
}
