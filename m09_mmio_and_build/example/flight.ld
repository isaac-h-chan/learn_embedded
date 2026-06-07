/* flight.ld — EXAMPLE linker script (reference only; not built here).
   Maps program sections to a microcontroller's FLASH and RAM. Read alongside README §3. */

MEMORY {
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K   /* code + constants live here */
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K   /* variables, stack live here */
}

/* Top of stack = end of RAM (stack grows downward). */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS {
  .isr_vector : { KEEP(*(.isr_vector)) } > FLASH   /* interrupt vector table (m10) */
  .text   : { *(.text*)   }              > FLASH   /* executable code */
  .rodata : { *(.rodata*) }              > FLASH   /* const data */

  /* .data: initialized globals. Values stored in FLASH, copied to RAM at startup. */
  _sidata = LOADADDR(.data);
  .data : {
    _sdata = .;
    *(.data*)
    _edata = .;
  } > RAM AT> FLASH

  /* .bss: zero-initialized globals. Zeroed at startup. Occupies RAM only. */
  .bss : {
    _sbss = .;
    *(.bss*)
    _ebss = .;
  } > RAM
}
