#include "solution/uart.h"
namespace solution {
void Uart::Write(uint8_t byte) {
  while ((regs_->status & kTxReady) == 0) { /* busy-wait for TX ready */ }
  regs_->data = byte;
}
uint8_t Uart::Read() {
  while ((regs_->status & kRxReady) == 0) { /* busy-wait for RX ready */ }
  return static_cast<uint8_t>(regs_->data);
}
}  // namespace solution
