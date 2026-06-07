// risky.cc — WORKS but breaks flight rules. Clean it up (see exercise README). Keep test green.
#include "exercise/risky.h"

namespace exercise {

int g_last_sum;  // VIOLATION 5: unnecessary global (smallest-scope rule). Remove it.

int SumFirstN(const int* data, int n) {
  int sum;                       // VIOLATION 2: uninitialized. Should be int sum = 0;
  // VIOLATION 3: no guard on negative/zero n.
  for (int i = 0; i < n; ++i) {
    sum += data[i];
  }
  g_last_sum = sum;              // VIOLATION 5 again: writing the needless global.
  return sum;
}

int FindIndex(const int* data, int n, int target) {
  int i = 0;
  // VIOLATION 1 + 4: unbounded loop with a magic cap; reads out of bounds if target absent.
  while (true) {
    if (i >= 1000) return -1;    // magic number cap; and -1 magic sentinel
    if (data[i] == target) return i;   // if target never matches within n, this reads OOB
    ++i;
  }
}

}  // namespace exercise
