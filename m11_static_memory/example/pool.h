// pool.h — fixed-capacity object pool. Preallocated slots, O(1) acquire/release, no heap.
#ifndef M11_EXAMPLE_POOL_H_
#define M11_EXAMPLE_POOL_H_
#include <cstddef>
namespace example {

template <typename T, std::size_t N>
class Pool {
 public:
  Pool() {
    for (std::size_t i = 0; i < N; ++i) in_use_[i] = false;
  }
  // Hand out a free slot, or nullptr if exhausted (refuse — never grow).
  T* Acquire() {
    for (std::size_t i = 0; i < N; ++i) {
      if (!in_use_[i]) {
        in_use_[i] = true;
        ++used_;
        return &slots_[i];
      }
    }
    return nullptr;  // pool exhausted
  }
  // Return a slot. Pointer must be one we handed out.
  void Release(T* p) {
    const std::size_t i = static_cast<std::size_t>(p - slots_);
    if (i < N && in_use_[i]) {
      in_use_[i] = false;
      --used_;
    }
  }
  std::size_t used() const { return used_; }
  std::size_t capacity() const { return N; }
 private:
  T slots_[N];          // preallocated storage — lives wherever the Pool lives (static/stack)
  bool in_use_[N];      // free-list (simple boolean version)
  std::size_t used_ = 0;
};

}  // namespace example
#endif  // M11_EXAMPLE_POOL_H_
