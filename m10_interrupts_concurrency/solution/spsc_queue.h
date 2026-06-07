#ifndef M10_SOLUTION_SPSC_QUEUE_H_
#define M10_SOLUTION_SPSC_QUEUE_H_
#include <atomic>
#include <cstddef>
namespace solution {
template <typename T, std::size_t N>
class SpscQueue {
 public:
  bool Push(const T& v) {
    const std::size_t tail = tail_.load(std::memory_order_relaxed);
    const std::size_t next = (tail + 1) % N;
    if (next == head_.load(std::memory_order_acquire)) return false;
    data_[tail] = v;
    tail_.store(next, std::memory_order_release);
    return true;
  }
  bool Pop(T* out) {
    const std::size_t head = head_.load(std::memory_order_relaxed);
    if (head == tail_.load(std::memory_order_acquire)) return false;
    *out = data_[head];
    head_.store((head + 1) % N, std::memory_order_release);
    return true;
  }
 private:
  T data_[N];
  std::atomic<std::size_t> head_{0};
  std::atomic<std::size_t> tail_{0};
};
}  // namespace solution
#endif  // M10_SOLUTION_SPSC_QUEUE_H_
