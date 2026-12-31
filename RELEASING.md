# Release procedure

Build from the intended title and engine default-branch pins using the
[shared builder](docs/BUILDING.md), with `--profile release` explicitly selected.
Retain the source/build identity and preserve accepted gameplay results.
Original BIOS/disc images, extracted programs, captures, generated source and
personal saves do not belong in a release. The declared empty backup seed is
derived by the input recipe and checked by its fixed identity.

Package through the pinned Genesis engine:

```powershell
python external/segacdrecomp/external/segagenesisrecomp/tools/package_title.py `
  --title title.json --build-dir 'G:\Builds\SonicCD\game' --platform windows `
  --output 'G:\Releases\SonicCD-0.0.10-windows-x64.zip'
```

The shared packager checks source lineage, build quality, runtime closure,
embedded-data policy and required notices. Its declared converter freezer
produces the self-contained disc helper and its runtime licenses. Keep MinGW,
winpthreads, statically linked libraries and bundled font notices with the
package; staged DLL names alone are not a complete dependency inventory.

Confirm the packaged program starts through its actual shared Play button and
retain the per-CPU exit report. Validate archive contents and hashes. Create the
draft with tag `v0.0.10` and its exact title commit; check tag, target, asset size
and SHA-256 through the release API before publication. Keep one current asset
per platform. A Windows-only candidate does not establish other-platform builds.
