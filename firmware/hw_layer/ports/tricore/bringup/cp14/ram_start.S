/* Synthetic QEMU RAM entry only, not a physical reset vector. */
.section .ram_start,"ax",@progbits
.global ram_start
.type ram_start,@function
ram_start:
    movh.a %a10,0xd000
    lea %a10,[%a10]0x3f00
    movh.a %a2,0xd000
    lea %a2,[%a2]0x40
    mov %d0,0
    mov %d1,2048
1:  st.w [%a2+]4,%d0
    add %d1,-1
    jne %d1,0,1b
    movh.a %a2,0xd000
    lea %a2,[%a2]0x40
    movh %d2,0x000d
    addi %d2,%d2,2
    mov %d1,127
2:  st.w [%a2]0,%d2
    lea %a2,[%a2]64
    add %d2,1
    add %d1,-1
    jne %d1,0,2b
    mtcr $pcxi,%d0
    movh %d2,0x000d
    addi %d2,%d2,126
    mtcr $lcx,%d2
    movh %d2,0x000d
    addi %d2,%d2,1
    mtcr $fcx,%d2
    isync
    /* Clear test BSS using linker bounds. */
    movh.a %a2,hi:__bss_start
    lea %a2,[%a2]lo:__bss_start
    movh.a %a3,hi:__bss_end
    lea %a3,[%a3]lo:__bss_end
3:  jeq.a %a2,%a3,4f
    st.w [%a2+]4,%d0
    j 3b
4:  j guest_entry
.size ram_start,.-ram_start
