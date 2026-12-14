# Agent instructions

This repository owns the shared Qualcomm SM8250 (Snapdragon 865) platform
support for UniXNU: controller resources, configuration fragments, device-tree
includes and the patch series that every SM8250 device repository selects. Board
wiring stays in the device repository (`UniXNU-<device>`).

Read the following before editing:

| Task | Required reading |
| --- | --- |
| Every change | [Porting](https://unixnu.com/porting/), [SoC support](https://unixnu.com/porting/soc-support), [device repository](https://unixnu.com/porting/device-repository) |
| Hardware | [Device trees](https://unixnu.com/porting/device-tree), `dts/sm8250.dtsi` (shared nodes), the selected board DTS |
| Shared platform data | `kits/Sm8250Platform/`, `soc.toml` |
| Kernel | [Source and patches](https://unixnu.com/xnu/source-and-patches), `patches/xnu/series` |
| Components | [Component catalog](https://unixnu.com/reference/components), `soc.toml` |

`soc.toml` is the entry point: it names the platform, the source revision the
facts come from, and the components every device of this SoC inherits. A device
repository pins this repository in `feeds.toml` and records the reviewed commit
in `unixnu.lock`.

Run from the UniXNU checkout with a device repository as the target:

```sh
./unixnu defconfig <device>_defconfig -D ../UniXNU-<device>
./unixnu status --json -D ../UniXNU-<device>
./unixnu tree -D ../UniXNU-<device>
```

Check the resolved fragments, patch order and DTS includes from the `status`
report before changing anything shared: an array here replaces the inherited
array for every device that does not override it.

Keep board-specific values out of this repository. If one board needs a
different fragment, patch order or include, the device repository overrides it
in its own `board.toml`. Write concise English and describe current behaviour
with direct statements.
