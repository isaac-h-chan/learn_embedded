#ifndef M15_SOLUTION_WATCHDOG_H_
#define M15_SOLUTION_WATCHDOG_H_
#include <cstdint>
namespace solution {
class IClock {
 public:
  virtual ~IClock() = default;
  virtual uint32_t NowMs() const = 0;
};
class Watchdog {
 public:
  Watchdog(const IClock& clock, uint32_t timeout_ms)
      : clock_(clock), timeout_ms_(timeout_ms), last_pet_(clock.NowMs()) {}
  void Pet() { last_pet_ = clock_.NowMs(); }
  bool Tripped() const { return (clock_.NowMs() - last_pet_) > timeout_ms_; }
 private:
  const IClock& clock_;
  uint32_t timeout_ms_;
  uint32_t last_pet_;
};
}  // namespace solution
#endif  // M15_SOLUTION_WATCHDOG_H_
