#include "solution/ptrutil.h"
namespace solution {
void Swap(int& a, int& b) {
  int tmp = a;
  a = b;
  b = tmp;
}
int& LargerOf(int& a, int& b) { return (a >= b) ? a : b; }
int SumConst(const int* data, std::size_t n) {
  int sum = 0;
  for (std::size_t i = 0; i < n; ++i) sum += data[i];
  return sum;
}
void ScaleAll(int* data, std::size_t n, int factor) {
  for (std::size_t i = 0; i < n; ++i) data[i] *= factor;
}
}  // namespace solution
