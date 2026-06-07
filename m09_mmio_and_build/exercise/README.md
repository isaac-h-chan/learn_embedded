# Exercise — a mock UART driver (poll-status-then-access)

Write the canonical embedded driver: busy-wait on a status bit, then touch a data register.
Fully host-testable against a mock register block.

## Files
```
exercise/
  uart.h        <- register block + Uart class skeleton. READ.
  uart.cc       <- TODOs: Write() and Read().
  uart_test.cc  <- given. Make pass.
  BUILD.bazel   <- complete.
```

## The mock peripheral
`UartRegs` has:
- `status` — bit 0 = TX_READY (can transmit), bit 1 = RX_READY (a byte is waiting).
- `data`   — write to transmit; read to receive.

## Implement (in uart.cc)
1. `void Write(uint8_t byte)` — spin `while (!(status & TX_READY)) {}`, then `data = byte`.
2. `uint8_t Read()` — spin `while (!(status & RX_READY)) {}`, then `return data`.

(Constants `kTxReady = 1<<0`, `kRxReady = 1<<1` are in uart.h.)

## How the test simulates hardware
The test pre-sets the ready bits in the mock before calling, so the busy-wait passes
immediately (no real blocking). It checks that `Write` puts the byte in `data` and `Read`
returns what's in `data`. Read the test to see the pattern.

## Run
```bash
cd m09_mmio_and_build
bazel test //exercise:uart_test
```

## Note
On real hardware the spin actually waits for the peripheral. In tests we pre-satisfy the
condition. Same code, two contexts — the m15 testing module formalizes this.

Reference in `solution/`.
