# Flipendo Switch 2 — porting status

**Updated:** 2026-12-23 Europe/Moscow  
**Verdict:** Playable HP1 NRO SHA-256 `9d3a193a0ccd00b0ef67eb90f0bd39e356582541dbf038a506150642c03748b2`. HP1/HP2 detection accepts `HP.exe` / `Game.exe` without matching a checksum. The release NRO has no NX2 Capture, shows an English copyright splash, and embeds an original NRO icon.

The published NRO keeps:

- write-through save packages (`PackageStreamWriter::WriteBytes` writes the temp file during serialize)
- authored live particles on the spell-training pattern
- ZR-release hitch gate (`SwitchStartupClickTrace()` returns false)

Game files are not in this repository. Users copy their own install to `sdmc:/switch/flipendo/games/HP/` and point `Settings.json` at that folder. See `README.md`.

| Milestone | Status |
| --- | --- |
| Switch compile and NRO packaging | Done |
| Vulkan present, pad, touch, audio | In the playable NRO |
| Playable HP1 | Playable after supplying user-owned game files |
| HP2 | Same engine paths; not the focus of this release |

Pins:

- SurrealEngine `e679ce6f9f914eef3209b484971aa56bceb4d54b`
- Flipendo desktop base `v1.11`
