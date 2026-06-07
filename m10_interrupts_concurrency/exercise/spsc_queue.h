// spsc_queue.h — lock-free SPSC ring buffer. Implement Push/Pop (see README).
#ifndef M10_EXERCISE_SPSC_QUEUE_H_
#define M10_EXERCISE_SPSC_QUEUE_H_
#include <atomic>
#include <cstddef>
namespace exercise {

template <typename T, std::size_t N>
class SpscQueue {
 public:
  bool Push(const T& v) {
    // TODO
    return false;
  }
  bool Pop(T* out) {
    // TODO
    return false;
  }
 private:
  T data_[N];
  std::atomic<std::size_t> head_{0};  // consumer writes
  std::atomic<std::size_t> tail_{0};  // producer writes
};

}  // namespace exercise
#endif  // M10_EXERCISE_SPSC_QUEUE_H_
