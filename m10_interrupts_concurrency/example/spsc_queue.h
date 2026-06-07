// spsc_queue.h — lock-free single-producer/single-consumer ring buffer.
// Producer ONLY calls Push (writes tail_). Consumer ONLY calls Pop (writes head_).
// Each side reads the other's atomic index. No locks, no disabling interrupts.
#ifndef M10_EXAMPLE_SPSC_QUEUE_H_
#define M10_EXAMPLE_SPSC_QUEUE_H_
#include <atomic>
#include <cstddef>
namespace example {

template <typename T, std::size_t N>
class SpscQueue {
 public:
  // Producer side. Returns false if full.
  bool Push(const T& v) {
    const std::size_t tail = tail_.load(std::memory_order_relaxed);
    const std::size_t next = (tail + 1) % N;
    if (next == head_.load(std::memory_order_acquire)) return false;  // full
    data_[tail] = v;
    tail_.store(next, std::memory_order_release);  // publish the write
    return true;
  }
  // Consumer side. Returns false if empty.
  bool Pop(T* out) {
    const std::size_t head = head_.load(std::memory_order_relaxed);
    if (head == tail_.load(std::memory_order_acquire)) return false;  // empty
    *out = data_[head];
    head_.store((head + 1) % N, std::memory_order_release);
    return true;
  }
 private:
  // One slot is kept empty to distinguish full from empty without a shared counter.
  T data_[N];
  std::atomic<std::size_t> head_{0};  // consumer writes, producer reads
  std::atomic<std::size_t> tail_{0};  // producer writes, consumer reads
};

}  // namespace example
#endif  // M10_EXAMPLE_SPSC_QUEUE_H_
