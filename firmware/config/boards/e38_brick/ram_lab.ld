/* SPDX-License-Identifier: GPL-3.0-or-later */
OUTPUT_FORMAT(elf32-powerpc)
OUTPUT_ARCH(powerpc)
ENTRY(_lab_start)
MEMORY { CALRAM (rwx) : ORIGIN = 0x003f8000, LENGTH = 32K }
PHDRS { code PT_LOAD FLAGS(5); data PT_LOAD FLAGS(6); }
SECTIONS {
  .text : { KEEP(*(.text.entry)) *(.text .text.*) *(.rodata .rodata.*) } > CALRAM :code
  .data ALIGN(16) : { *(.data .data.*) *(.sdata .sdata.*) } > CALRAM :data
  .bss ALIGN(16) (NOLOAD) : { __bss_start = .; *(.bss .bss.*) *(.sbss .sbss.*) *(COMMON) . = ALIGN(16); __bss_end = .; } > CALRAM :data
  .unsupported : { KEEP(*(.init_array .init_array.* .fini_array .fini_array.* .ctors .dtors .got .got.* .plt .eh_frame .gcc_except_table .tdata .tbss)) } > CALRAM :data
  __stack_top = ORIGIN(CALRAM) + LENGTH(CALRAM);
  __stack_bottom = __stack_top - 4096;
  ASSERT(SIZEOF(.unsupported) == 0, "unsupported runtime section")
  ASSERT(__bss_end <= __stack_bottom, "CALRAM image overlaps reserved stack")
  /DISCARD/ : { *(.comment .note.GNU-stack .llvm_addrsig) }
}
