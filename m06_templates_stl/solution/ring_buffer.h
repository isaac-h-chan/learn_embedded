#ifndef M06_SOLUTION_RING_BUFFER_H_
#define M06_SOLUTION_RING_BUFFER_H_
#include <cstddef>
namespace solution {
template <typename T, std::size_t N>
class RingBuffer {
 public:
  bool Push(const T& v) {
    if (full()) return false;
    data_[tail_] = v;
    tail_ = (tail_ + 1) % N;
    ++count_;
    return true;
  }
  bool Pop(T* out) {
    if (empty()) return false;
    *out = data_[head_];
    head_ = (head_ + 1) % N;
    --count_;
    return true;
  }
  bool empty() const { return count_ == 0; }
  bool full() const { return count_ == N; }
  std::size_t size() const { return count_; }
  std::size_t capacity() const { return N; }
 private:
  T data_[N];
  std::size_t head_ = 0;
  std::size_t tail_ = 0;
  std::size_t count_ = 0;
};
}  // namespace solution
#endif  // M06_SOLUTION_RING_BUFFER_H_
