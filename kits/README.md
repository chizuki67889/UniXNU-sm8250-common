# kits

Shared SM8250 platform operations live here, each as a directory. The first is
`Sm8250Platform`: the SM8250 platform constants that kernel and firmware code
share, mirroring `dts/sm8250.dtsi`.

A kit is selected like any shared component once the upstream component catalog
(`components.toml` in UniXNU) lists it with `kind = "kit"`, this repository and
`path = "kits/<name>"`; a board then adds its ID to `[components] include`.
