ENTRY(ram_start)
MEMORY {
    CODE (rx) : ORIGIN = 0xd4000000, LENGTH = 48K
    DATA (rw) : ORIGIN = 0xd0004000, LENGTH = 16K
}
SECTIONS {
    .text : { KEEP(*(.ram_start)) *(.text .text.*) *(.rodata .rodata.*) *(._ZN*) } > CODE
    .data : { *(.data .data.* .sdata .sdata.*) } > DATA
    .bss (NOLOAD) : { __bss_start = .; *(.bss .bss.* .sbss .sbss.* COMMON) . = ALIGN(4); __bss_end = .; } > DATA
}
ASSERT(SIZEOF(.data) == 0, "RAM fixture does not implement data relocation")
