/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
#include <stddef.h>
namespace mpc5xx {
struct alignas(16) ExceptionFrame {
    uint32_t backchain, reserved;
    uint32_t gpr[32];
    uint32_t cr, lr, ctr, xer, srr0, srr1;
    uint32_t padding[4];
};
static_assert(sizeof(ExceptionFrame)==176, "assembly frame size");
static_assert(offsetof(ExceptionFrame,gpr)==8, "gpr offset");
static_assert(offsetof(ExceptionFrame,cr)==136, "cr offset");
static_assert(offsetof(ExceptionFrame,lr)==140, "lr offset");
static_assert(offsetof(ExceptionFrame,ctr)==144, "ctr offset");
static_assert(offsetof(ExceptionFrame,xer)==148, "xer offset");
static_assert(offsetof(ExceptionFrame,srr0)==152, "srr0 offset");
static_assert(offsetof(ExceptionFrame,srr1)==156, "srr1 offset");
constexpr uint32_t ExternalInterruptOffset=0x500;
constexpr uint32_t DecrementerOffset=0x900;
}
