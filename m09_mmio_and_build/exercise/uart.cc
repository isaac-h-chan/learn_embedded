#include "exercise/uart.h"
namespace exercise {

void Uart::Write(uint8_t byte) {
  // TODO: while (!(regs_->status & kTxReady)) {}   then  regs_->data = byte;
}

uint8_t Uart::Read() {
  // TODO: while (!(regs_->status & kRxReady)) {}   then  return regs_->data;
  return 0;
}

}  // namespace exercise
