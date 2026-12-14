# UniXNU-sm8250-common

Shared Qualcomm SM8250 (Snapdragon 865) support for UniXNU device ports. A
device repository selects this source in `feeds.toml`; only resources several
SM8250 boards share belong here, board wiring stays in the device repository.

| Path | Contents |
| --- | --- |
| `soc.toml` | Format 2 SoC description: source pin and component selection |
| `configs/sm8250.config` | SM8250 platform settings in the Linux Kconfig form the source pin uses; the XNU build reads the `CONFIG_XNU_*` keys and ignores the rest |
| `dts/sm8250.dtsi` | Shared SM8250 nodes the board DTS includes: CPUs, PSCI, GICv3, UFS host |
| `patches/xnu/series` | XNU patch series applied for this SoC (empty while nothing is shared) |
| `kits/` | Shared SM8250 platform operations: `Sm8250Platform` (constants that mirror the DTSI) |
| `AGENTS.md` | What this repository owns, what the device repositories own, and the commands that resolve a device against it |

Used by [UniXNU-kebab](https://github.com/chizuki67889/UniXNU-kebab) through the
`soc` source in its `feeds.toml`.

## Device tree

`dts/sm8250.dtsi` holds the SM8250 resources every board shares: the eight CPUs
(four Cortex-A55, four Cortex-A77, 19.2 MHz timebase), the PSCI node, the GICv3
distributor/redistributors and the UFS host controller. The board DTS includes it
and adds the board's own nodes: `model`, `compatible`, the memory window and the
reservations the bootloader reads (for kebab, `cont_splash_region@9c000000`).
The ADT generator exports the nodes tagged with `unixnu,adt-name` (`gic`,
`ufshc`) under `/arm-io`.

The values come from the SM8250 vendor firmware (the OnePlus 8T live device tree
and the ACPI MADT); the `soc.toml` source pin names the mainline Linux tree that
is the reference for the controller layout. Board-specific values (memory,
framebuffer, UEFI FD load region, partition geometry) live in the device
repository and in its `porting.toml`, not here.

## Build

Run from a UniXNU checkout with a device repository as the target:

```sh
./unixnu defconfig <device>_defconfig -D ../UniXNU-<device>
./unixnu fetch -D ../UniXNU-<device>
./unixnu status --json -D ../UniXNU-<device>
./unixnu tree -D ../UniXNU-<device>
```

## Verified devices

No SM8250 device is complete yet. The OnePlus 8T (kebab) port is in bring-up:
firmware, boot menu, payload and DarwinBoot run, the kernel reaches `mountroot`
and the UFS link is up, while the first UFS command is still blocked. Its
[record](https://github.com/chizuki67889/UniXNU-kebab/blob/main/porting.toml)
carries the current state.

## Platform constants

Measured on the SM8250 silicon and shared by every board; the per-board values
are in the device repository.

| Item | Value |
| --- | --- |
| GIC distributor | `0x17A00000`, 64 KiB |
| GIC redistributor | `0x17A60000`, 1 MiB, stride `0x20000` |
| Virtual timer INTID | 27 |
| Timer frequency | 19.2 MHz |
| PSCI | `smc`; eight cores at MPIDR affinities `0x000,0x100,...,0x700` |

## License

BSD-2-Clause-Patent; see `LICENSE`.
