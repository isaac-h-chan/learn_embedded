#include <cstdio>
#include <optional>
#include "example/commands.h"

using example::Status;

int main() {
  std::puts("Pattern A — status code + out-param:");
  for (int code : {5, 0, 200}) {
    int norm = -1;
    Status s = example::ValidateStatus(code, &norm);
    std::printf("  code=%-3d -> status=%-11s norm=%d\n",
                code, example::StatusName(s), norm);
  }

  std::puts("\nPattern B — std::optional:");
  for (int code : {5, 0, 200}) {
    auto v = example::ValidateOptional(code);
    if (v) std::printf("  code=%-3d -> ok, value=%d\n", code, *v);
    else   std::printf("  code=%-3d -> nullopt (invalid)\n", code);
  }
  return 0;
}
