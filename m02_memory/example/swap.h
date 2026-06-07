// swap.h — two ways to swap, to contrast references vs pointers.

#ifndef M02_EXAMPLE_SWAP_H_
#define M02_EXAMPLE_SWAP_H_

namespace example {

// Reference version: clean call site `SwapRef(a, b)`. Cannot be null. Preferred in C++.
void SwapRef(int& a, int& b);

// Pointer version: call site `SwapPtr(&a, &b)`. Could be null (we don't guard here to keep
// it simple) — shows the older C-style idiom you'll still meet in flight code.
void SwapPtr(int* a, int* b);

}  // namespace example

#endif  // M02_EXAMPLE_SWAP_H_
