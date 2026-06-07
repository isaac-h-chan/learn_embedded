#ifndef M09_SOLUTION_UART_H_
#define M09_SOLUTION_UART_H_
#include <cstdint>
namespace solution {
struct UartRegs {
  volatile uint32_t status;
  volatile uint32_t data;
};
constexpr uint32_t kTxReady = 1u << 0;
constexpr uint32_t kRxReady = 1u << 1;
class Uart {
 public:
  explicit Uart(UartRegs* regs) : regs_(regs) {}
  void Write(uint8_t byte);
  uint8_t Read();
 private:
  UartRegs* regs_;
};
}  // namespace solution
#endif  // M09_SOLUTION_UART_H_
