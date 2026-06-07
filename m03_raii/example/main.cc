// main.cc — watch RAII destruction order and early-return safety.
#include <cstdio>
#include "example/scoped_resource.h"

using example::ScopedResource;

static void EarlyReturn(bool bail) {
  ScopedResource r(99);
  if (bail) {
    std::puts("  bailing early...");
    return;            // dtor for r STILL runs -> "release 99"
  }
  std::puts("  finished normally");
}

int main() {
  std::puts("nested scope:");
  {
    ScopedResource a(1);
    ScopedResource b(2);
    ScopedResource c(3);
    // destroyed in REVERSE: 3, then 2, then 1
  }
  std::printf("live after block = %d\n\n", ScopedResource::LiveCount());

  std::puts("early-return safety:");
  EarlyReturn(true);
  std::printf("live after early return = %d\n", ScopedResource::LiveCount());
  return 0;
}
