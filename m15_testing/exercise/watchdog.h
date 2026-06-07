// watchdog.h — implement Watchdog (see README). IClock is the injectable seam.
#ifndef M15_EXERCISE_WATCHDOG_H_
#define M15_EXERCISE_WATCHDOG_H_
#include <cstdint>
namespace exercise {

class IClock {
 public:
  virtual ~IClock() = default;
  virtual uint32_t NowMs() const = 0;
};

class Watchdog {
 public:
  Watchdog(const IClock& clock, uint32_t timeout_ms)
      : clock_(clock), timeout_ms_(timeout_ms) {
    // TODO: initialize last_pet_ to clock_.NowMs() (start "petted").
  }
  void Pet() {
    // TODO: last_pet_ = clock_.NowMs();
  }
  bool Tripped() const {
    // TODO: return (clock_.NowMs() - last_pet_) > timeout_ms_;
    return false;
  }
 private:
  const IClock& clock_;
  uint32_t timeout_ms_;
  uint32_t last_pet_ = 0;
};

}  // namespace exercise
#endif  // M15_EXERCISE_WATCHDOG_H_
