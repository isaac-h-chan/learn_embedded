// scheduler.h — implement the cyclic scheduler (see README).
#ifndef M13_EXERCISE_SCHEDULER_H_
#define M13_EXERCISE_SCHEDULER_H_
#include <cstddef>
namespace exercise {

using TaskFn = void (*)(void* ctx);

class CyclicScheduler {
 public:
  static constexpr std::size_t kMaxTasks = 8;

  bool Add(TaskFn fn, void* ctx, unsigned period) {
    // TODO
    return false;
  }
  void Tick() {
    // TODO: ++tick_; for each task, if tick_ % period == 0, fn(ctx).
  }
  unsigned tick() const { return tick_; }

 private:
  struct Entry { TaskFn fn; void* ctx; unsigned period; };
  Entry tasks_[kMaxTasks];
  std::size_t count_ = 0;
  unsigned tick_ = 0;
};

}  // namespace exercise
#endif  // M13_EXERCISE_SCHEDULER_H_
