#include <cstdio>
#include <utility>
#include "example/buffer.h"

using example::Buffer;

static Buffer MakeBuffer() {
  Buffer b(4);
  for (std::size_t i = 0; i < b.size(); ++i) b.set(i, static_cast<int>(i * 10));
  return b;  // returned by value -> moved (or elided), NOT deep-copied
}

int main() {
  std::puts("construct:");
  Buffer a(3);
  a.set(0, 1); a.set(1, 2); a.set(2, 3);

  std::puts("\ncopy (deep):");
  Buffer copy = a;             // copy constructor -> deep copy
  copy.set(0, 999);            // prove independence
  std::printf("a[0]=%d  copy[0]=%d  (independent)\n", a.at(0), copy.at(0));

  std::puts("\nmove:");
  Buffer moved = std::move(a); // move constructor -> steals a's array
  std::printf("moved size=%zu, a size after move=%zu (emptied)\n", moved.size(), a.size());

  std::puts("\nreturn-by-value:");
  Buffer made = MakeBuffer();  // move or elision, no deep copy
  std::printf("made[1]=%d\n", made.at(1));

  std::printf("\ntotal deep copies=%d, moves=%d\n",
              Buffer::DeepCopyCount(), Buffer::MoveCount());
  return 0;
}
