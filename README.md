# Sonic CD Recompiled

Play the original **Sonic CD** on Windows and Linux, with native recompilation,
recomp-ui settings, adaptive widescreen and faster resident file loading.

[Download 0.0.10](https://github.com/mstan/SonicCDRecomp/releases/tag/v0.0.10) ·
[Getting started](#getting-started) · [Build from source](docs/BUILDING.md) ·
[Report a bug](https://github.com/mstan/SonicCDRecomp/issues/new/choose)

<table>
  <tr>
    <td width="50%"><img src="docs/screenshots/palmtree-panic-wide.png" width="440" alt="Palmtree Panic with expanded scenery, Sonic and the original HUD"><br><strong>Adaptive widescreen</strong><br>Real stage scenery follows the window's aspect ratio.</td>
    <td width="50%"><img src="docs/screenshots/tidal-tempest.png" width="440" alt="Sonic on Tidal Tempest's blue platforms beneath its volcanic background"><br><strong>The original stages</strong><br>Present, Past, Good Future and Bad Future.</td>
  </tr>
  <tr>
    <td width="50%"><img src="docs/screenshots/special-stage.png" width="440" alt="Sonic chasing a UFO through the first special stage, with its original centered projection"><br><strong>Special stages</strong><br>The original projection and HUD are preserved.</td>
    <td width="50%"><img src="docs/screenshots/settings.png" width="440" alt="The recomp-ui settings menu over Palmtree Panic"><br><strong>recomp-ui</strong><br>Change display, graphics and audio settings in game.</td>
  </tr>
</table>

Screenshots are from the native Windows build. Special stages and cinematic
scenes retain their original presentation; widescreen expansion applies to
supported normal stages.

## Getting started

You supply your original **Sonic CD US disc image and Sega CD BIOS**.
Neither is included. See [supported inputs](docs/INPUTS.md) for the qualified
revision identities.

1. Extract `SonicCD-0.0.10-windows-x64.zip` into a writable folder.
2. Run `SonicCD.exe`, select your BIOS and disc, then press **Play**.
3. Press **Enter** at the original title/menu screens to start.

The shared launcher accepts an SGCD image or the original CUE/BIN disc set.
It prepares the disc automatically; keep the tracks beside their CUE.
Release packages include the converter, so players need no Python installation.
Selected inputs are remembered in the shared per-user Sega CD library.

The game starts in a normal window with audio and **Widescreen / Fit to screen**
enabled. Its launcher Mods page offers original aspect, Fit to screen, 16:9,
21:9 and 32:9, plus an independent input-recording choice. Press **F1** or
**Esc** for in-game settings. Existing saved display/input choices are kept.
Native backup saves and settings stay under `userdata` beside the executable;
existing files beside an older executable are also retained. Keep your saves
when updating. [Usage and source builds](docs/USAGE.md) describe other platforms
and command-line input paths.

## Controls

| Action | Keyboard | Controller |
|---|---|---|
| Move | Arrow keys | D-pad / left stick |
| A / B / C | Z / X / C | X / A / B |
| Start | Enter | Start |
| Settings | F1 / Esc | Back |
| Pause emulation | P | Settings menu |

Player 2 is available in the launcher and stays off until you assign it a
keyboard or a second pad. Keyboard defaults are I/K/J/L, N/M/, for A/B/C, and
Right Shift for Start. Retail play is one player; port 2 is used by the title
screen cloud code and by Start on pad 2 during a stage demo.

## What's included

- Original Main/Sub 68000 and Z80 programs use guarded native code with counted fallback.
- Original stages, time travel, bosses, special stages, ending and credits.
- Original FM/PSG, PCM and CD audio, and persistent Sega CD backup RAM.
- Adaptive stage widescreen, original-aspect and fixed 16:9 options.
- Window, filtering and volume controls through recomp-ui.

This is an early release. [Validation and known limits](docs/VALIDATION.md)
distinguishes tested outcomes from unverified coverage. It does not include
the separate S3K campaign adaptation, Shadow mod, netplay or save-state/rewind UI.

## Source and credits

SonicCDRecomp pins [segacdrecomp](https://github.com/mstan/segacdrecomp), the shared
Sega CD engine for native recompilation. The engine supplies the Sega CD devices,
execution timeline and native generation tools, and pins the shared Genesis hardware and
CPU cores. Sonic CD supplies the title-specific code and input recipe.
The [build guide](docs/BUILDING.md) explains the owned-input generation pipeline.

Project code uses [PolyForm Noncommercial 1.0.0](LICENSE).
[Third-party notices](THIRD-PARTY-LICENSES.md) and component license texts ship
with the downloads. These licenses do not grant rights to Sonic CD or its BIOS.
Sonic CD and its characters belong to SEGA. This is an unofficial fan project.

## License

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.
