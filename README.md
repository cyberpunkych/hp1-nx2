# Flipendo for Nintendo Switch 2

This repository is the Switch 2 port of [Flipendo](https://github.com/kroplabeskidu/flipendo), an open-source engine for KnowWonder's Harry Potter PC games, built on [SurrealEngine](https://github.com/dpjudas/SurrealEngine).

**You need your own copy of the game.** This repository and the release NRO contain no Harry Potter maps, packages, music, textures, movies, or other purchased game files.

Flipendo's own code is GPL-3.0. `src/engine/` is SurrealEngine (zlib). Harry Potter is a trademark of Warner Bros. Entertainment. Game data is copyright EA / KnowWonder and is not included.

## What the release contains

A GitHub release for this port should contain only:

| File | Purpose |
| --- | --- |
| `Flipendo-Switch2.nro` | Playable homebrew binary. SHA-256 `1f9d60e0a41e7318c257a6438989a632f22d5a241db804dc981e615026e0f2fc` (26549551 bytes). Romfs inside the NRO holds original SurrealEngine UI resources (`SurrealEngine.pk3` and Noto fonts) and the copyright splash, not game data. |
| `SHA256SUMS` | Checksum of that NRO. |
| `README.md` | These instructions. |

Do not attach maps, packages, music, textures, movies, `HP.exe`, or a dumped game folder.

This NRO keeps the write-through save writer, the spell-training particle restore, and the ZR-release hitch gate. Dialogue MPEG clips keep every frame through the last frame, so a line no longer drops its ending. On launch it shows an English copyright splash that names cyberpunkych and https://github.com/cyberpunkych/hp1-nx2. The splash stays until A is pressed and shows the prompt `Press A to continue`. That A starts the selected game. The homebrew icon is an original drawing of glasses, a lightning mark, a red stone, and an open book. Neither image uses purchased game art.

The copyright splash source is `tools/switch2/release-art/copyright-splash.bmp`. The NRO icon source is `tools/switch2/release-art/nro-icon.jpg`. The splash is drawn from `src/surreal-patches/0004-switch2-platform.patch` (`SwitchBitmapPresenter` in `SurrealWidgets/src/window/switch/switch_bitmap_present.cpp`). The icon is embedded by `tools/switch2/docker-package-nro-inner.sh`.

## Supply your own game files

Copy the install folder from a PC copy of **Harry Potter and the Philosopher's / Sorcerer's Stone** (2001). The folder must contain at least:

```
HP/
  System/     HP.exe, *.u, *.ini, *.int
  Maps/       *.unr
  Textures/   *.utx
  Sounds/     *.uax
  Music/      *.umx
```

On the Switch 2 SD card, place that folder at:

```
sdmc:/switch/flipendo/games/HP/
```

The engine looks up the folder from `Games.SearchList` in:

```
sdmc:/switch/flipendo/SurrealEngine/Settings.json
```

If that file is missing, or `SearchList` is empty, the Switch 2 NRO uses exactly:

```json
"SearchList": ["sdmc:/switch/flipendo/games/HP"]
```

A working example is in [`tools/switch2/Settings.json.example`](tools/switch2/Settings.json.example):

```json
{
  "Games": {
    "LastSelected": 0,
    "SearchList": ["sdmc:/switch/flipendo/games/HP"]
  },
  "RenderDevice": {
    "Antialias": "MSAA4x",
    "Bloom": false,
    "BloomAmount": 128,
    "Gamma": "D3D9",
    "GammaCorrectScreenshots": false,
    "Hdr": false,
    "HdrScale": 128,
    "Light": "Normal",
    "Type": "Vulkan",
    "UseDebugLayer": false,
    "UseVSync": true
  },
  "ShowFpsCounter": false,
  "EnableLogging": false
}
```

The Switch Folders tab cannot add a path. Leave `SearchList` empty, or omit `Settings.json`, and the NRO uses the HP folder above. A non-empty `SearchList` is used as written.

If `Settings.json` is missing, the NRO creates it with `"ShowFpsCounter": false`, `"EnableLogging": false`, and the default `SearchList`. The FPS counter and FPS graph stay hidden unless that field is `true`. A missing field is treated as `false`. A UTF-8 BOM on `Settings.json` is accepted, and `"ShowFpsCounter": true` is kept across launches.

Log files stay off unless `Settings.json` has `"EnableLogging": true`. A missing `EnableLogging` field is treated as `false`. With the default, the NRO writes no `startup.log`, `SE-Log-LastRun.txt`, or crash log under `sdmc:/switch/flipendo/`. Settings and saves are unchanged.

Chamber of Secrets (HP2, 2002) uses the same engine. This Switch 2 NRO was exercised on HP1.

Any `System/HP.exe` (or the long Philosopher's / Sorcerer's Stone executable names) is accepted. The Switch 2 build does not reject a Harry Potter install because `HP.exe` has a different checksum.

Saves for the HP1 folder above are written under `sdmc:/switch/flipendo/games/HP/Save/`.

## Run the NRO on Switch 2

1. Copy `Flipendo-Switch2.nro` to the SD card, for example `sdmc:/switch/Flipendo-Switch2.nro`.
2. Copy your game files to `sdmc:/switch/flipendo/games/HP/` as above.
3. Leave `sdmc:/switch/flipendo/SurrealEngine/Settings.json` absent, or with an empty `SearchList`. The NRO then uses `"SearchList": ["sdmc:/switch/flipendo/games/HP"]`.
4. Keep `sdmc:/switch/flipendo/` writable. The NRO already embeds `SurrealEngine.pk3` and Noto fonts in romfs.
5. Launch the NRO from the homebrew menu. The copyright splash stays up until you press A. That A starts the game.
6. Confirm the file hash before copying:

```sh
sha256sum Flipendo-Switch2.nro
# 1f9d60e0a41e7318c257a6438989a632f22d5a241db804dc981e615026e0f2fc
```

Controls used on this port:

| Input | Action |
| --- | --- |
| Left stick | Move in game; move the menu cursor |
| Right stick | Look |
| ZR | Click / fire (same as left mouse) |
| A | Enter |
| B or Plus | Escape |
| Touch screen | Move the cursor and hold click |

The FPS counter and FPS graph stay hidden by default. Set `"ShowFpsCounter": true` in `Settings.json` to show both. That value stays true after the next launch.

Logging is off by default. Set `"EnableLogging": true` in `Settings.json` to write `startup.log` and `SE-Log-LastRun.txt`. Leave the field out, or set it to `false`, and the NRO writes no log files to the SD card.

## Build

You need:

- Git
- Docker
- A local Switch 2 SDK image tagged `ounce-devkit:latest` (this repository does not ship SDK files or credentials)

Clone with the SurrealEngine submodule, then build:

```sh
git clone --recursive https://github.com/cyberpunkych/hp1-nx2.git
cd hp1-nx2
bash tools/switch2/build-switch2.sh
```

`tools/switch2/build-switch2.sh`:

1. Applies `src/surreal-patches/` to the pinned SurrealEngine submodule.
2. Cross-compiles inside `ounce-devkit:latest`.
3. Packs original SurrealEngine UI resources into `SurrealEngine.pk3`.
4. Writes `dist/switch2/Flipendo-Switch2.nro`.

The published playable NRO was built with `FLIPENDO_SWITCH2_DIAG=ON`. A rebuild is not expected to match the published SHA-256 byte for byte.

Linux desktop tests, without the Switch SDK:

```sh
bash tools/apply_patches.sh
cmake -S src/engine -B build-linux -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-linux --target SurrealEngine FlipendoTests
build-linux/FlipendoTests
python3 tools/check_repo.py
```

Do not commit game files. `.gitignore` already rejects `*.u`, `*.unr`, `*.utx`, `*.uax`, `*.umx`, and `*.usa`.

## Source layout

| Path | Role |
| --- | --- |
| `src/knowwonder/`, `src/hp1/`, `src/hp2/` | Flipendo game code |
| `src/engine/` | SurrealEngine submodule |
| `src/surreal-patches/` | Switch 2 and Flipendo engine patches |
| `tools/switch2/` | NRO, pk3, and Switch 2 build scripts |
| `tools/switch2/release-art/` | Original copyright splash BMP and NRO icon JPEG |
| `docs/` | Desktop docs plus Switch 2 port notes |

Desktop Flipendo documentation remains in `CONTRIBUTING.md` and `docs/`. Switch 2 packaging notes are in `docs/NRO_PACKAGING.md` and `docs/PK3_PACKAGING.md`.
