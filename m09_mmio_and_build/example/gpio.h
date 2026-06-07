// gpio.h — a GPIO driver written against a register-block pointer.
// On hardware the pointer is 0x40020000 (real MMIO); in tests it points at a mock struct.
// SAME driver code either way -> host-testable. This is the core FSW host-test trick.
#ifndef M09_EXAMPLE_GPIO_H_
#define M09_EXAMPLE_GPIO_H_
#include <cstdint>
namespace example {

// Models a GPIO peripheral's register block. `volatile` because on real hardware these
// change underneath the program (and the compiler must not optimize accesses away).
struct GpioRegs {
  volatile uint32_t mode;    // 0x00: pin mode bits
  volatile uint32_t output;  // 0x04: drive pins
  volatile uint32_t input;   // 0x08: read pins (read-only on HW)
};

class Gpio {
 public:
  explicit Gpio(GpioRegs* regs) : regs_(regs) {}
  void SetHigh(uint32_t pin) { regs_->output |=  (1u << pin); }
  void SetLow(uint32_t pin)  { regs_->output &= ~(1u << pin); }
  bool ReadInput(uint32_t pin) const { return ((regs_->input >> pin) & 1u) != 0; }
 private:
  GpioRegs* regs_;
};

}  // namespace example
#endif  // M09_EXAMPLE_GPIO_H_
