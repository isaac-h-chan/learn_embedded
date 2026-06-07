#include <cstdio>
#include "example/gpio.h"

int main() {
  // On real hardware: auto* regs = reinterpret_cast<example::GpioRegs*>(0x40020000u);
  // On host: a normal struct in memory acts as the mock peripheral.
  example::GpioRegs mock{};
  example::Gpio gpio(&mock);

  gpio.SetHigh(5);
  std::printf("output after SetHigh(5) = 0x%08X\n", mock.output);
  gpio.SetLow(5);
  std::printf("output after SetLow(5)  = 0x%08X\n", mock.output);

  mock.input = (1u << 3);   // simulate hardware driving input pin 3 high
  std::printf("input pin3 = %d, pin4 = %d\n", gpio.ReadInput(3), gpio.ReadInput(4));
  return 0;
}
