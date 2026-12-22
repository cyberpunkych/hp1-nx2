# Flipendo Switch 2 — porting status

**Updated:** 2026-12-23 Europe/Moscow  
**Verdict:** Playable HP1 NRO SHA-256 `4cd22c95ad8496e5441118221da56346c3c43892bd5f794a611d877f41d82dcb`. HP1/HP2 detection accepts `HP.exe` / `Game.exe` without matching a checksum. The release NRO was rebuilt without the NX2 Capture debug transport.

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
