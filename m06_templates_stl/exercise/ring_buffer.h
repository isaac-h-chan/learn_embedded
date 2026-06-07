// ring_buffer.h — fixed-capacity circular FIFO. Header-only template. Implement the TODOs.
#ifndef M06_EXERCISE_RING_BUFFER_H_
#define M06_EXERCISE_RING_BUFFER_H_

#include <cstddef>

namespace exercise {

template <typename T, std::size_t N>
class RingBuffer {
 public:
  bool Push(const T& v) {
    // TODO: if full, return false. Else store at tail_, advance tail_ (mod N), ++count_.
    return false;
  }

  bool Pop(T* out) {
    // TODO: if empty, return false. Else *out = data_[head_], advance head_ (mod N), --count_.
    return false;
  }

  bool empty() const { return count_ == 0; }
  bool full() const { return count_ == N; }
  std::size_t size() const { return count_; }
  std::size_t capacity() const { return N; }

 private:
  T data_[N];
  std::size_t head_ = 0;   // read position (oldest element)
  std::size_t tail_ = 0;   // write position (next free slot)
  std::size_t count_ = 0;  // number of elements currently stored
};

}  // namespace exercise

#endif  // M06_EXERCISE_RING_BUFFER_H_
