ENTRY(guest_entry)
MEMORY {
    CODE (rx) : ORIGIN = 0xd4000000, LENGTH = 48K
    DATA (rw) : ORIGIN = 0xd0004000, LENGTH = 16K
}
SECTIONS {
    .text : { *(.text .text.*) *(.rodata .rodata.*) *(._ZN*) } > CODE
    .data : { *(.data .data.* .sdata .sdata.*) } > DATA
    .bss (NOLOAD) : { *(.bss .bss.* .sbss .sbss.* COMMON) } > DATA
}
