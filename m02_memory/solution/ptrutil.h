#ifndef M02_SOLUTION_PTRUTIL_H_
#define M02_SOLUTION_PTRUTIL_H_
#include <cstddef>
namespace solution {
void Swap(int& a, int& b);
int& LargerOf(int& a, int& b);
int SumConst(const int* data, std::size_t n);
void ScaleAll(int* data, std::size_t n, int factor);
}  // namespace solution
#endif  // M02_SOLUTION_PTRUTIL_H_
