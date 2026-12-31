# Changelog

## 0.0.10 - 2026-12-31

Windows x64 update. Live player 2 is available in the launcher so retail
port-2 uses work, including the title-screen cloud code. Player 2 stays off
until you assign it a keyboard or a second pad. Pins the Sega CD engine with
that input path. Linux builds remain paused.

## 0.0.5 - 2026-11-01

Windows x64 update pinned to the completed shared engine optimization campaign. Uses whole-program native optimization and a fresh game profile, with less repeated execution and memory work. Adds optional GPU internal resolution for hardware-rendered native scenes; existing custom and widescreen presentation remains available. Preserves native backup RAM, deterministic audio and current-build restore behavior. Automated matched gameplay, native output/audio/BRAM and full16x readback qualification passed before release; results are workload-specific, not a universal frame-rate claim. Earlier Linux builds remain available.

## 0.0.4 - 2026-10-28

Windows x64 update pinned to the approved shared engine. Reduces repeated original-image composition, uses owned guarded instruction spans and compact equivalent native catalogs, and retains complete media validation and portable fallback. Existing resident native loading service is unchanged. Owner visual checks and matched state/pixel/audio qualification passed. No universal frame-rate claim; earlier Linux release remains available.

## 0.0.3 - 2026-10-27

- Keep the verified data track resident and service ordinary game file reads
  directly from those sectors, shortening stage and time-travel loading.
- Use Windows platform SHA-256 for full disc verification at startup, retaining
  complete portable verification when the provider is unavailable.
- Preserve original file parsing, resource bytes, decompression, scene handoffs,
  music calls and movie streaming. Unsupported requests use the original native
  file routine; game speed and audio clocks remain unchanged.

## 0.0.1 - Initial public release

- Original Sonic CD US running through native Main/Sub68000 and Z80 recompilation.
- Windows x64 and Linux x86_64 downloads with owned BIOS/disc selection.
- Original audio and persistent backup RAM saves.
- recomp-ui display, graphics and audio settings.
- Adaptive normal-stage widescreen with Fit to screen.
- Reproducible owned-input generation/build instructions and published validation limits.
