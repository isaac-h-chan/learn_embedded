// monitor.h — testable hardware-facing code via injected interfaces (IClock, ISensor).
#ifndef M15_EXAMPLE_MONITOR_H_
#define M15_EXAMPLE_MONITOR_H_
#include <cstdint>
namespace example {

// Abstract seams: production injects real hardware; tests inject fakes.
class IClock {
 public:
  virtual ~IClock() = default;
  virtual uint32_t NowMs() const = 0;
};
class ISensor {
 public:
  virtual ~ISensor() = default;
  virtual int Read() const = 0;   // e.g. millivolts, temperature, etc.
};

// A timeout helper built on an injected clock.
class Timeout {
 public:
  Timeout(const IClock& clock, uint32_t deadline_ms) : clock_(clock), deadline_(deadline_ms) {}
  bool Expired() const { return clock_.NowMs() >= deadline_; }
 private:
  const IClock& clock_;
  uint32_t deadline_;
};

// Raises a fault flag when the sensor reading leaves [lo, hi].
class SensorMonitor {
 public:
  SensorMonitor(const ISensor& sensor, int lo, int hi)
      : sensor_(sensor), lo_(lo), hi_(hi) {}
  // Returns true if reading is in band; sets fault_ otherwise.
  bool Sample() {
    int v = sensor_.Read();
    if (v < lo_ || v > hi_) { fault_ = true; return false; }
    return true;
  }
  bool fault() const { return fault_; }
 private:
  const ISensor& sensor_;
  int lo_, hi_;
  bool fault_ = false;
};

}  // namespace example
#endif  // M15_EXAMPLE_MONITOR_H_
