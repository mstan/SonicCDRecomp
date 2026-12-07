# Original-input native generation

Use the [common build command](BUILDING.md). The title recipe
`tools/segacd/sonic_cd_us_recipe.json.gz` contains identities, source extents,
entry addresses and deterministic discovery procedures, rather than game bytes.
The engine builds the pinned CPU generators and compiles one native module
per distinct program image (CPU, load address, bytes) in the build tree.
Modules are keyed by content, so an unchanged module is not rebuilt.
Discovery captures remain private generation inputs.

`tools/segacd/sonic_cd_native_seeds.json` lists extra function entries as
module SHA-256 plus offset, folded from development runs with the engine's
`tools/segacd/fold_seeds.py`. It holds no game bytes.

At runtime, a compiled function runs only after its bytes are proven to match
the loaded program; anything else, including changed or modded code, runs in
the counted portable fallback. The exit log reports native, interpreted and
missed work separately per CPU.

The standard app owns Play, input/settings, diagnostics, saves and media handling.
Sonic CD supplies its identities, service hooks and stage widescreen renderer.
All generated C/header files, captured RAM, BIOS and disc bytes stay outside the
source repository and release payload.
