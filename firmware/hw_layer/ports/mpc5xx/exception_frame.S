/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Integer-only exception frame experiment. Valid aligned stack required.
 * Non-nested, no C calls, no FPU instructions, no interrupt acknowledge.
 * Not installed at hardware vectors. Do not use as an active ISR. */
.section .text.exception_lab,"ax",@progbits
.globl mpc5xx_lab_capture
.type mpc5xx_lab_capture,@function
mpc5xx_lab_capture:
    stwu 1,-176(1)
    stw 0,8(1)
    stmw 2,16(1)
    lwz 0,0(1)
    stw 0,12(1)
    mfcr 0
    stw 0,136(1)
    mflr 0
    stw 0,140(1)
    mfctr 0
    stw 0,144(1)
    mfxer 0
    stw 0,148(1)
    mfsrr0 0
    stw 0,152(1)
    mfsrr1 0
    stw 0,156(1)
.globl mpc5xx_lab_captured
mpc5xx_lab_captured:
    b mpc5xx_lab_captured
.size mpc5xx_lab_capture,.-mpc5xx_lab_capture
.globl mpc5xx_lab_resume
.type mpc5xx_lab_resume,@function
mpc5xx_lab_resume:
    lwz 0,136(1)
    mtcr 0
    lwz 0,140(1)
    mtlr 0
    lwz 0,144(1)
    mtctr 0
    lwz 0,148(1)
    mtxer 0
    lwz 0,152(1)
    mtsrr0 0
    lwz 0,156(1)
    mtsrr1 0
    lmw 2,16(1)
    lwz 0,8(1)
    lwz 1,12(1)
    rfi
.size mpc5xx_lab_resume,.-mpc5xx_lab_resume
