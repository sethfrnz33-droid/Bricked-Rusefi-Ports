/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Lab entry only: CALRAM must already be mapped and instruction-fetchable.
 * No reset vector, clock, interrupt, watchdog or peripheral setup. */
.section .text.entry,"ax",@progbits
.globl _lab_start
.type _lab_start,@function
_lab_start:
    lis 1,__stack_top@ha
    addi 1,1,__stack_top@l
    li 0,0
    stwu 0,-16(1)
    lis 3,__bss_start@ha
    addi 3,3,__bss_start@l
    lis 4,__bss_end@ha
    addi 4,4,__bss_end@l
1:  cmplw 3,4
    bge 2f
    stb 0,0(3)
    addi 3,3,1
    b 1b
2:  bl e38_lab_main
.globl _lab_stop
_lab_stop:
    b _lab_stop
.size _lab_start,.-_lab_start
