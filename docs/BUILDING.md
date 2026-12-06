# Build from original inputs

Clone this repository recursively. The title contains its manifest, original-input
recipe, identities, artwork and game hook bodies. The pinned engines own the
launcher, generators, build pipeline and packager.

Requirements: Python 3.10+, CMake 3.24+, Ninja and a C/C++ compiler. Windows
uses MinGW GCC; Linux also needs the SDL2 development package and pkg-config.
The original BIOS/disc files are read-only inputs. Generation stays in the build
tree; generated C, captures and original program files are never committed.

```powershell
python external/segacdrecomp/external/segagenesisrecomp/tools/build_title.py `
  --title . --rom 'D:\Owned\Sonic CD.cue' --input 'BIOS=D:\Owned\bios.bin' `
  --build-dir 'G:\Builds\SonicCD\game' --cache-dir 'G:\Builds\engine-cache' `
  --profile quick --jobs 4
```

Use the same command on Linux with native paths. An SGCD image can be used
instead of CUE/BIN. The shared builder invokes the Sega CD input provider,
generates and qualifies the guarded CPU catalogs, then builds the common app.
It reuses the retained build tree and compiler cache. HLE is the default;
`--execution lle` and `--execution qa-stop` are deliberate named build choices.
Every normal HLE build has counted main 68000, sub 68000 and Z80 fallback.

For distribution, select `--profile release` explicitly. See
[the release procedure](../RELEASING.md). A quick build is for iteration and
review, and the shared packager rejects it as a release.
