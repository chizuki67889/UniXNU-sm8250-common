# Sm8250Platform

Shared Qualcomm SM8250 platform data for the boards this repository serves. The
values are the SoC resources that every SM8250 board uses; the board DTS
includes them from `dts/sm8250.dtsi` and the firmware brings the PHY and clocks
up before the kernel reads the UFS host.

| Item | Value |
| --- | --- |
| GICv3 distributor | `0x17A00000`, 64 KiB |
| GICv3 redistributors | `0x17A60000`, 1 MiB, `0x20000` stride (eight cores) |
| Virtual timer | PPI 27 |
| CPU timebase | 19.2 MHz |
| UFS host controller | `0x01D84000`, `0x30000` bytes (UFSHCI 3.1) |
| First DRAM bank | `0x80000000` |
| CPU affinities | `0x000..0x300` Cortex-A55, `0x400..0x700` Cortex-A77 |

`Sm8250Platform.h` carries the same constants for kernel and firmware code so a
component does not repeat them.

## Wiring

The SoC kit is selected like any shared component: the upstream component
catalog (`components.toml` in UniXNU) has to list it with `kind = "kit"`,
repository `https://github.com/chizuki67889/UniXNU-sm8250-common` and
`path = "kits/Sm8250Platform"`. A board then adds `Sm8250Platform` to
`[components] include` and its sources to `[kernel] archives`. Until that catalog
entry exists the directory holds the shared data only; the kebab port takes its
values from `dts/sm8250.dtsi` and its kernel patch.
