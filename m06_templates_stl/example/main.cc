#include <algorithm>   // std::sort, std::find
#include <array>       // std::array — fixed size, no heap (FSW-friendly)
#include <cstdio>
#include <numeric>     // std::accumulate
#include "example/containers.h"

int main() {
  std::puts("function template Clamp:");
  std::printf("  Clamp(150,0,100)=%d  Clamp(2.5,0.0,1.0)=%.1f\n",
              example::Clamp(150, 0, 100), example::Clamp(2.5, 0.0, 1.0));

  std::puts("\nclass template Stack<int,4> (no heap):");
  example::Stack<int, 4> s;
  for (int v : {10, 20, 30}) s.Push(v);
  std::printf("  size=%zu cap=%zu\n", s.size(), s.capacity());
  int top = 0;
  s.Pop(&top);
  std::printf("  popped %d, size now %zu\n", top, s.size());

  std::puts("\nSTL over std::array (fixed size, no heap):");
  std::array<int, 5> a = {5, 3, 1, 4, 2};
  std::sort(a.begin(), a.end());
  std::printf("  sorted: %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4]);
  int sum = std::accumulate(a.begin(), a.end(), 0);
  std::printf("  sum=%d\n", sum);
  auto it = std::find(a.begin(), a.end(), 3);
  std::printf("  found 3 at index %ld\n", it - a.begin());

  // NOTE: std::vector<int> would also work here but allocates on the HEAP and can
  // reallocate. In flight hot paths we prefer std::array / fixed buffers. See README §4.
  return 0;
}
