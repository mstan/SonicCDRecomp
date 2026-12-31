# Playing Sonic CD

Extract the Windows release ZIP and run `SonicCD.exe`. Select the supported
original BIOS and disc in the shared launcher, then press Play. CUE/BIN
conversion is automatic; release packages contain the converter. The shared
per-user Sega CD library remembers the selected files. Inputs are not included
in downloads, and originals remain read-only.

Native saves and settings use `userdata` beside the executable. Older files
beside the executable are kept. A new profile receives only the qualified empty
backup seed; an existing save is never replaced. Keep your save/settings files
when updating. Input recordings are stored in the profile's `logs` folder.

The launcher Mods page offers Widescreen (on, Fit to screen by default; Off is
the native picture), 16:9, 21:9 and 32:9, and independent input recording.
Special stages and cinematics retain their original presentation. F1/Esc or
controller Back opens the in-game settings menu. The game starts windowed;
saved audio, bindings and presentation choices are preserved.

Keyboard defaults are arrows, Z/X/C and Enter; the launcher's controller editor
changes the bindings used by the game. Controller defaults are D-pad/left stick,
X/A/B and Start. Player 2 is listed in the launcher and stays off until you
assign it a keyboard or a second pad. Player 2 keyboard defaults are I/K/J/L,
N/M/, and Right Shift. P pauses emulation. Background automated runs can use the
existing explicit input/save/settings arguments while retaining real Play:

```sh
SonicCD --bios /path/to/bios.bin --disc /path/to/disc.sgcd \
  --backup /path/to/test.brm --settings /path/to/test-settings.ini
```

Linux uses the same common app/build pipeline; current Windows validation does
not establish a new Linux or macOS release. When using an AppImage, portable
userdata belongs beside the AppImage, outside its read-only mount.
