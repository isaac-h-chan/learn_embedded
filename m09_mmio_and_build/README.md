# M09 — Memory-mapped I/O, the no-OS build, linker scripts, startup

> **Goal:** Understand how embedded code talks to hardware (memory-mapped I/O), and how a
> bare-metal program is actually built and laid out in memory — cross-compilation, linker
> scripts, the startup sequence before `main()`. On your laptop we *simulate* MMIO; the
> concepts are exactly the real thing.

On a desktop, the OS stands between you and the hardware. In flight software there's often
**no OS** (bare metal) or a thin RTOS — your code runs directly on the CPU and pokes hardware
registers itself. This module is the bridge from "C++ on a laptop" to "C++ on a chip."

---

## 1. Memory-mapped I/O (MMIO): hardware looks like memory

On embedded CPUs, peripherals (GPIO, UART, timers, ADCs) are controlled by **registers that
live at fixed memory addresses**. Reading/writing those addresses *is* talking to the
hardware.

```cpp
// A GPIO output register lives at, say, 0x4002'0014 on some MCU.
volatile uint32_t* const gpio_out =
    reinterpret_cast<volatile uint32_t*>(0x40020014u);

*gpio_out |= (1u << 5);   // set bit 5 -> drives a physical pin high (turns on an LED, etc.)
```

Two non-negotiables (both from m08):
- **`volatile`** — the value can change due to hardware; the compiler must not cache/elide it.
- **exact-width types** (`uint32_t`) — the register is exactly 32 bits.

Real code models a whole peripheral as a `volatile`-member struct overlaid at the base address:

```cpp
struct GpioRegs {
  volatile uint32_t mode;    // offset 0x00
  volatile uint32_t output;  // offset 0x04
  volatile uint32_t input;   // offset 0x08
};
auto* gpio = reinterpret_cast<GpioRegs*>(0x40020000u);
gpio->output = 0;
```

> **`>> COMPREHENSIVE`** — Vendors ship CMSIS / SVD-generated headers defining these structs
> and bit masks for every peripheral. Read-modify-write on a register (`reg |= bit`) is racy
> against an ISR (m10) and sometimes against hardware (write-1-to-clear registers!) — you must
> know each register's semantics from the datasheet. "Datasheet-driven development" is the job.

---

## 2. Cross-compilation: building for a chip that isn't your laptop

Your laptop is x86/ARM-with-an-OS. The flight CPU might be an ARM Cortex-M, a SPARC LEON
(common in space), or a RISC-V — with no OS. You can't run that binary locally; you
**cross-compile**: a compiler running on your host emits code for a *different* target
("host" vs "target").

- Toolchain example: `arm-none-eabi-gcc` — "ARM, no vendor, embedded ABI." The `none` = no OS.
- In Bazel this is **toolchain + platform** configuration: you define the target platform and a
  cross-compiling toolchain, then `bazel build --platforms=//platforms:flight_cpu //...`
  produces a binary for the chip. Same `cc_library`/`cc_binary` you already know — Bazel picks
  the right compiler per platform. (This is *why* m00 stressed Bazel's multi-platform story.)

> **`>> COMPREHENSIVE`** — Setting up a cross toolchain in Bazel (custom `cc_toolchain`,
> `--platforms`, `select()` for target-specific code) is a real chunk of FSW build engineering.
> You usually *inherit* your team's setup rather than build it. Key mental model: the **same
> source** builds for host (to unit-test, m15) and for target (to fly). Keeping code
> host-buildable is a deliberate discipline — it's how you test flight logic on your laptop.

---

## 3. The linker script: where everything lives in memory

On a desktop the OS loads your program. Bare metal has no loader — **you** must tell the linker
exactly which physical memory each part of the program goes into. That's the **linker script**
(`.ld`).

A microcontroller's memory map is roughly:
- **FLASH** (e.g. `0x0800'0000`) — nonvolatile; holds code (`.text`) and constants (`.rodata`)
  and the initial values of variables.
- **RAM** (e.g. `0x2000'0000`) — volatile; holds initialized variables (`.data`), zero-init
  variables (`.bss`), the stack, and the heap (if any).

The linker script defines those regions and assigns **sections** to them:

```ld
MEMORY {
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}
SECTIONS {
  .text   : { *(.text*) }   > FLASH   /* code */
  .rodata : { *(.rodata*) } > FLASH   /* const data */
  .data   : { *(.data*)  }  > RAM AT> FLASH  /* init values stored in FLASH, copied to RAM */
  .bss    : { *(.bss*)   }  > RAM      /* zero-initialized */
}
```

This is the *physical* answer to m02's "where does data live": the linker script maps each
storage class to a hardware region. A too-large stack array overflowing into `.bss` is a real
bug you can read straight off the memory map.

> **`>> COMPREHENSIVE`** — Section placement, alignment, `.isr_vector` (the interrupt vector
> table, m10), placing critical code in fast RAM, reserving regions for bootloaders. Linker
> scripts are arcane but learnable; you'll mostly tweak an existing one. `arm-none-eabi-size`
> and the `.map` file tell you exactly how much FLASH/RAM you've used — watching those numbers
> is routine FSW work.

---

## 4. Startup: what runs before `main()`

On a desktop, the C runtime sets everything up invisibly. Bare metal, *you* (or a tiny startup
file) do it. On reset, the CPU jumps to a **reset handler** that must, before calling `main()`:

1. Set up the **stack pointer** (from the vector table / linker symbol).
2. **Copy `.data`** from FLASH to RAM (initialized globals' starting values live in FLASH).
3. **Zero `.bss`** (zero-initialized globals).
4. (Optionally) run C++ **static constructors**.
5. Call `main()` — which on embedded **never returns** (it's an infinite control loop).

```cpp
// conceptual reset handler
void Reset_Handler() {
  CopyDataSectionFromFlashToRam();   // .data
  ZeroBssSection();                  // .bss
  CallStaticConstructors();          // C++ global ctors
  main();                            // never returns
  while (true) {}                    // safety: trap if it ever does
}
```

Understanding this demystifies "why is my global zero/garbage before main" and "why does C++
static-init order matter on embedded" (the infamous *static initialization order fiasco* —
avoid cross-TU dependencies between global objects).

---

## 5. Worked example (host simulation)

You don't have a board, so `example/` **simulates** a peripheral: a `MockRegisterBlock` is a
plain `volatile`-style struct in normal memory that your driver code pokes exactly as it would
real MMIO. This lets you write and unit-test driver logic *on your laptop* — which is precisely
the FSW host-test discipline from §2.

```bash
cd m09_mmio_and_build
bazel run  //example:gpio_demo
bazel test //example:gpio_test
```

`example/gpio.{h,cc}` is a GPIO driver written against a register-block pointer. In the demo it
points at a mock block; on real hardware the same code points at `0x40020000`. **Same driver,
testable on host.** There's also a heavily-commented `example/flight.ld` linker script and
`example/startup_notes.md` to read (not built — reference material).

---

## 6. Your exercise

`exercise/` gives you a mock UART peripheral (status + data registers) and asks you to write a
driver: `Write(byte)` that busy-waits on the "TX ready" status bit then writes the data
register, and `Read()` that waits for "RX ready" then reads. Tests drive it against a mock
register block that simulates the ready bits. Details in `exercise/README.md`. Reference in
`solution/`.

This is the canonical embedded driver shape — poll a status bit, then touch a data register —
and you can fully test it on your laptop.

---

## Checklist before m10

- [ ] I can explain MMIO and write a `volatile` register access.
- [ ] I can model a peripheral as a `volatile`-member struct at a base address.
- [ ] I know what cross-compilation is and that the same source builds for host and target.
- [ ] I can read a simple linker script and map sections (`.text/.data/.bss`) to FLASH/RAM.
- [ ] I can describe the startup steps before `main()` (stack, `.data` copy, `.bss` zero, ctors).
- [ ] I can write + host-test a poll-status-then-access driver against a mock register block.
