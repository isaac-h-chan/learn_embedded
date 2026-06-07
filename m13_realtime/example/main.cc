#include <cstdio>
#include "example/scheduler.h"

static void Fast(void* ctx) { (*static_cast<int*>(ctx))++; }   // counts how often it runs

int main() {
  example::CyclicScheduler sched;
  int fast_count = 0, slow_count = 0;
  sched.Add(Fast, &fast_count, /*period=*/1);   // every tick
  sched.Add(Fast, &slow_count, /*period=*/5);   // every 5 ticks

  for (int i = 0; i < 10; ++i) sched.Tick();

  std::printf("after 10 ticks: fast ran %d times, slow ran %d times\n",
              fast_count, slow_count);   // 10 and 2
  return 0;
}
