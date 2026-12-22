# Flipendo Switch 2 — porting status

**Updated:** 2026-12-23 Europe/Moscow  
**Verdict:** Playable HP1 NRO SHA-256 `cc27ce93f85051e3357d730314dff5ec52870674a70a03e43a9baa015cc4781c`. HP1/HP2 detection accepts `HP.exe` / `Game.exe` without matching a checksum.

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
