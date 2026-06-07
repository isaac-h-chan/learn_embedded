// scheduler.h — a tiny cyclic-executive simulator. Tasks run when their period elapses.
// Models the bare-metal main-loop shape on the host so it's deterministic + testable.
#ifndef M13_EXAMPLE_SCHEDULER_H_
#define M13_EXAMPLE_SCHEDULER_H_
#include <cstddef>
namespace example {

using TaskFn = void (*)(void* ctx);   // plain function pointer (no std::function — FSW style)

class CyclicScheduler {
 public:
  static constexpr std::size_t kMaxTasks = 8;

  // Register a task to run every `period` ticks. Returns false if table full or period 0.
  bool Add(TaskFn fn, void* ctx, unsigned period) {
    if (count_ >= kMaxTasks || period == 0) return false;
    tasks_[count_] = {fn, ctx, period};
    ++count_;
    return true;
  }

  // Advance one tick; run every task whose period divides the new tick count, in
  // registration order (deterministic).
  void Tick() {
    ++tick_;
    for (std::size_t i = 0; i < count_; ++i) {
      if (tick_ % tasks_[i].period == 0) tasks_[i].fn(tasks_[i].ctx);
    }
  }

  unsigned tick() const { return tick_; }

 private:
  struct Entry { TaskFn fn; void* ctx; unsigned period; };
  Entry tasks_[kMaxTasks];
  std::size_t count_ = 0;
  unsigned tick_ = 0;
};

}  // namespace example
#endif  // M13_EXAMPLE_SCHEDULER_H_
