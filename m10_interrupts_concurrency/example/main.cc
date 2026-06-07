#include <atomic>
#include <cstdio>
#include <thread>
#include "example/spsc_queue.h"

int main() {
  constexpr int kIters = 100000;

  // 1. BROKEN: plain int incremented by two threads -> lost updates.
  {
    int counter = 0;  // NOT atomic
    auto bump = [&] { for (int i = 0; i < kIters; ++i) counter++; };
    std::thread t1(bump), t2(bump);
    t1.join(); t2.join();
    std::printf("plain counter   = %d (expected %d) %s\n",
                counter, 2 * kIters, counter == 2 * kIters ? "" : "<-- LOST UPDATES");
  }

  // 2. CORRECT: std::atomic.
  {
    std::atomic<int> counter{0};
    auto bump = [&] { for (int i = 0; i < kIters; ++i) counter.fetch_add(1, std::memory_order_relaxed); };
    std::thread t1(bump), t2(bump);
    t1.join(); t2.join();
    std::printf("atomic counter  = %d (expected %d) OK\n", counter.load(), 2 * kIters);
  }

  // 3. SPSC ring buffer: producer thread -> consumer thread, no item lost.
  {
    example::SpscQueue<int, 64> q;
    long sum = 0;
    std::thread producer([&] {
      for (int i = 1; i <= kIters; ++i) while (!q.Push(i)) { /* spin if full */ }
    });
    std::thread consumer([&] {
      int v, got = 0;
      while (got < kIters) if (q.Pop(&v)) { sum += v; ++got; }
    });
    producer.join(); consumer.join();
    long expected = static_cast<long>(kIters) * (kIters + 1) / 2;
    std::printf("spsc sum        = %ld (expected %ld) %s\n",
                sum, expected, sum == expected ? "OK" : "<-- BUG");
  }
  return 0;
}
