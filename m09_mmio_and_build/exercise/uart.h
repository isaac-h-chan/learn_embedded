// uart.h — mock UART peripheral + driver. Implement Write/Read in uart.cc.
#ifndef M09_EXERCISE_UART_H_
#define M09_EXERCISE_UART_H_
#include <cstdint>
namespace exercise {

struct UartRegs {
  volatile uint32_t status;  // bit0 = TX_READY, bit1 = RX_READY
  volatile uint32_t data;    // write to TX, read from RX
};

constexpr uint32_t kTxReady = 1u << 0;
constexpr uint32_t kRxReady = 1u << 1;

class Uart {
 public:
  explicit Uart(UartRegs* regs) : regs_(regs) {}
  void Write(uint8_t byte);   // TODO
  uint8_t Read();             // TODO
 private:
  UartRegs* regs_;
};

}  // namespace exercise
#endif  // M09_EXERCISE_UART_H_
