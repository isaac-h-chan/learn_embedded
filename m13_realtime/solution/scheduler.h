#ifndef M13_SOLUTION_SCHEDULER_H_
#define M13_SOLUTION_SCHEDULER_H_
#include <cstddef>
namespace solution {
using TaskFn = void (*)(void* ctx);
class CyclicScheduler {
 public:
  static constexpr std::size_t kMaxTasks = 8;
  bool Add(TaskFn fn, void* ctx, unsigned period) {
    if (count_ >= kMaxTasks || period == 0) return false;
    tasks_[count_] = {fn, ctx, period};
    ++count_;
    return true;
  }
  void Tick() {
    ++tick_;
    for (std::size_t i = 0; i < count_; ++i)
      if (tick_ % tasks_[i].period == 0) tasks_[i].fn(tasks_[i].ctx);
  }
  unsigned tick() const { return tick_; }
 private:
  struct Entry { TaskFn fn; void* ctx; unsigned period; };
  Entry tasks_[kMaxTasks];
  std::size_t count_ = 0;
  unsigned tick_ = 0;
};
}  // namespace solution
#endif  // M13_SOLUTION_SCHEDULER_H_
