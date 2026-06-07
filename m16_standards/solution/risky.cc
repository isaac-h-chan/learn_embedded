// risky.cc — cleaned to flight standards. Behavior identical; violations fixed.
#include "solution/risky.h"

namespace solution {

int SumFirstN(const int* data, int n) {
  if (n <= 0) return 0;            // fix 3: guard bad input
  int sum = 0;                     // fix 2: initialized
  for (int i = 0; i < n; ++i) {    // fix 2/bounded
    sum += data[i];
  }
  return sum;                      // fix 5: no global
}

int FindIndex(const int* data, int n, int target) {
  for (int i = 0; i < n; ++i) {    // fix 1: bounded by n, no OOB
    if (data[i] == target) return i;
  }
  return kNotFound;                // fix 4: named sentinel, no magic cap
}

}  // namespace solution
