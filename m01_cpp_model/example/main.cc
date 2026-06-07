// main.cc — a SEPARATE translation unit. It only knows about greeter via greeter.h.
// At compile time, the compiler sees the DECLARATIONS and trusts the bodies exist.
// At link time, the linker connects these calls to the DEFINITIONS in greeter.o.

#include <cstdio>

#include "example/greeter.h"

int main() {
  const std::string msg = example::Greeting("Isaac");
  std::printf("%s\n", msg.c_str());  // .c_str() -> C string for printf (m02/m06)
  std::printf("vowels in that message: %d\n", example::CountVowels(msg));
  return 0;
}
