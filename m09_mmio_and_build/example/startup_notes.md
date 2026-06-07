# Startup sequence (reference)

On reset the CPU loads the initial stack pointer and PC from the vector table, then runs the
Reset handler, which must:

1. Copy `.data` init values from FLASH (`_sidata`) to RAM (`_sdata`.._edata`).
2. Zero `.bss` (`_sbss`.._ebss`).
3. Run C++ static constructors (`__libc_init_array` / `.init_array`).
4. Call `main()`.
5. Trap forever if `main()` returns (it shouldn't on embedded).

The linker symbols (`_sdata`, `_edata`, `_sbss`, `_ebss`, `_sidata`, `_estack`) come from
`flight.ld`. This is the glue between the linker script and the C startup code.
