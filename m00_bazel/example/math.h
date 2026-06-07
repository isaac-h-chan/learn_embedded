// math.h — the PUBLIC INTERFACE of the `math` library.
//
// Anything that depends on //example:math may #include this file. The .cc file is an
// implementation detail dependents never see. This header/implementation split is the
// fundamental unit of C++ modularity — we go deep on it in m01.

#ifndef M00_EXAMPLE_MATH_H_
#define M00_EXAMPLE_MATH_H_
// ^ "include guard". Prevents this header being pasted in twice if it's #included
//   through two paths. m01 explains why the C++ #include model needs this. For now:
//   every header gets a guard, name it after its path, done.

namespace example {

// Add two integers. (Trivial on purpose — m00 is about the BUILD, not the math.)
int Add(int a, int b);

// Clamp `value` into the inclusive range [lo, hi].
int Clamp(int value, int lo, int hi);

}  // namespace example

#endif  // M00_EXAMPLE_MATH_H_
