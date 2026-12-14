/* SPDX-License-Identifier: BSD-2-Clause-Patent */
/*
 * Qualcomm SM8250 (Snapdragon 865) shared platform constants.
 *
 * These mirror dts/sm8250.dtsi so kernel and firmware code can use the same
 * values without repeating them. The source is the SM8250 vendor firmware
 * (OnePlus 8T live device tree and ACPI MADT); the mainline Linux v6.12 SM8250
 * tree is the reference for the controller layout.
 */
#ifndef _SM8250_PLATFORM_H_
#define _SM8250_PLATFORM_H_

#define SM8250_GIC_DIST_BASE        0x17A00000UL
#define SM8250_GIC_DIST_SIZE        0x00010000UL
#define SM8250_GIC_REDIST_BASE      0x17A60000UL
#define SM8250_GIC_REDIST_SIZE      0x00100000UL
#define SM8250_GIC_REDIST_STRIDE    0x00020000UL
#define SM8250_VIRTUAL_TIMER_INTID  27U
#define SM8250_TIMEBASE_HZ          19200000UL

#define SM8250_UFS_HOST_BASE        0x01D84000UL
#define SM8250_UFS_HOST_SIZE        0x00030000UL

#define SM8250_DRAM_BASE            0x80000000UL
#define SM8250_CPU_COUNT            8U
#define SM8250_CPU_AFFINITIES       { 0x000, 0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700 }

#endif /* _SM8250_PLATFORM_H_ */
