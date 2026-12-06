# Original-input native generation

Use the [common build command](BUILDING.md). The title recipe
`tools/segacd/sonic_cd_us_recipe.json.gz` contains identities, source extents,
entry addresses and deterministic discovery procedures, rather than game bytes.
The engine builds the pinned CPU generators and prepares source catalogs in the
build tree. Discovery captures remain private generation inputs.

At runtime, the shared app derives guarded program bindings from the selected
original BIOS/disc. The existing verified sector archive reads the qualified
file extents; no extracted program directory or snapshot pack is requested.
Capture-only catalogs are not registered without original-derived bytes. A
missing or changed native instruction runs in the counted portable fallback.
The exit log reports native, interpreted and missed work separately per CPU.

The standard app owns Play, input/settings, diagnostics, saves and media handling.
Sonic CD supplies its identities, service hooks and stage widescreen renderer.
All generated C/header files, captured RAM, BIOS and disc bytes stay outside the
source repository and release payload.
