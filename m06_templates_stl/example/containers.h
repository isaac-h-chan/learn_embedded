// containers.h — header-only templates (templates live in headers; see m06 README §1).
#ifndef M06_EXAMPLE_CONTAINERS_H_
#define M06_EXAMPLE_CONTAINERS_H_

#include <cstddef>

namespace example {

// Function template: works for any type supporting < and >.
template <typename T>
T Clamp(T value, T lo, T hi) {
  if (value < lo) return lo;
  if (value > hi) return hi;
  return value;
}

// Class template: a fixed-capacity LIFO stack. NO HEAP — storage is an inline array of N.
// This is the FSW-style container: capacity chosen at compile time, deterministic, no malloc.
template <typename T, std::size_t N>
class Stack {
 public:
  bool Push(const T& v) {
    if (count_ >= N) return false;   // full — refuse rather than grow (no heap!)
    data_[count_++] = v;
    return true;
  }
  bool Pop(T* out) {
    if (count_ == 0) return false;   // empty
    *out = data_[--count_];
    return true;
  }
  std::size_t size() const { return count_; }
  std::size_t capacity() const { return N; }
  bool empty() const { return count_ == 0; }
  bool full() const { return count_ == N; }

 private:
  T data_[N];
  std::size_t count_ = 0;
};

}  // namespace example

#endif  // M06_EXAMPLE_CONTAINERS_H_
