# UniXNU-sm8250-common

Shared Qualcomm SM8250 (Snapdragon 865) support for UniXNU device ports. A
device repository selects this source in `feeds.toml`; only resources several
SM8250 boards share belong here, board wiring stays in the device repository.

| Path | Contents |
| --- | --- |
| `soc.toml` | Format 2 SoC description: source pin and component selection |
| `configs/sm8250.config` | SM8250 platform settings in the Linux Kconfig form the source pin uses; the XNU build reads the `CONFIG_XNU_*` keys and ignores the rest |
| `dts/sm8250.dtsi` | Mainline SM8250 device tree (Linux v6.12) as the reference for controller resources |
| `patches/xnu/series` | XNU patch series applied for this SoC (empty while nothing is shared) |
| `kits/` | Shared SM8250 platform operations (none extracted yet; see `kits/README.md`) |
| `AGENTS.md` | What this repository owns, what the device repositories own, and the commands that resolve a device against it |

Used by [UniXNU-kebab](https://github.com/chizuki67889/UniXNU-kebab) through the
`soc` source in its `feeds.toml`.

## Role of the device tree

`dts/sm8250.dtsi` is the reference for the controller resources every SM8250
board inherits. The SM8250 device repository that currently builds is kebab, and
its `dts/kebab.dts` is the phone's own compiled tree rather than an include of
this file: the vendor firmware carries properties (UFS host at `0x01D84000`,
`cont_splash_region` and the SMEM/RPMh nodes) that the mainline DTSI does not.
Board-specific values (memory, UART, framebuffer, UEFI FD load region, host
addresses) therefore live in the device repository and in its `porting.toml`,
not here.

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
