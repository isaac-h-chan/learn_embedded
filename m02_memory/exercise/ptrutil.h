// ptrutil.h — declarations + specs.
#ifndef M02_EXERCISE_PTRUTIL_H_
#define M02_EXERCISE_PTRUTIL_H_

#include <cstddef>  // std::size_t

namespace exercise {

// Swap a and b via references.
void Swap(int& a, int& b);

// Return a reference to whichever of a, b is larger (>=). Returning a reference lets the
// caller modify the larger one in place. (a and b alias the caller's vars, so this is safe.)
int& LargerOf(int& a, int& b);

// Sum n ints starting at data. const pointer: read-only.
int SumConst(const int* data, std::size_t n);

// Multiply each of the n ints at data by factor, in place. Non-const: we write.
void ScaleAll(int* data, std::size_t n, int factor);

}  // namespace exercise

#endif  // M02_EXERCISE_PTRUTIL_H_
