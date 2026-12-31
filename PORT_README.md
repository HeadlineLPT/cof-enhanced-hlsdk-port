# CoF:Enhanced HLSDK port

Source-only game-code port of the Cry of Fear HLSDK (`cl_dll` and `dlls`) for
the **CoF:Enhanced 0.4.0-test4 ABI**. It is maintained as a local fork of
[`hlsdk-portable`](https://github.com/SiemON-SMX/hlsdk-portable) and is intended
to be built against the CoF:Enhanced 0.4.0-test4 runtime, not the unmodified
retail engine.

The upstream `README.md` is kept untouched. This document describes the CoF
port additions, build/install requirements, branch layout, and known limits.

## Repository and branch status

The branch `mod/foodbar-expanded-inventory` contains the base port plus the
merged feature line:

- base port through `df8efc3` (`Fix syringe drop and re-pick ammo counts`):
  18-slot inventory/pager, hidden counts, notes, controller gate, save-path
  fix, dual-wield HUD/reload, clothes menu, and related fixes;
- merge commit `14c88d7` (`Merge LabyrinthMap feature line into mod branch`),
  bringing in `13bb34f` (M16 overlay), `e8aad8a` (doors/ambient),
  `da50582` (virtual `UpdateOnRemove` cleanup), and `4d3506e` (LabyrinthMap
  minimap);
- commit `7d81522` (`Disable inherited upstream CI workflows for source-only
  port`), which moves the upstream workflow YAML files to
  `.github/workflows.disabled/` so inherited Actions do not run.

The original first push at `df8efc3` was the base port only. The feature line
was subsequently merged into the branch and the feature refs are available on
`origin`:

| Branch | Tip | Relation to base `df8efc3` |
|---|---|---|
| `feat/labyrinth-minimap-20261230` | `4d3506e` | Contains `13bb34f`, `e8aad8a`, `da50582`, `4d3506e` |
| `fix/doors-ambient-20261230` | `da50582` | Contains `13bb34f`, `e8aad8a`, `da50582` |
| `feat/remake-m16-mode-overlay` | `13bb34f` | Contains `13bb34f` |
| `fix/citem-staircase-drop` | `23266fb` | Unused CItem experiment; closed no-fix and **not** merged/pushed |

The installed **LabyrinthMap** source is `4d3506e` (on
`feat/labyrinth-minimap-20261230` and merged into
`mod/foodbar-expanded-inventory`). Diagnostic branches (`diag/*`) are test-only
and must not be used for release.

## Features

### Base port on `mod/foodbar-expanded-inventory` (through `df8efc3`)

- **18-slot inventory and 5 pager pages** — ReCoF inventory/pager and notes
  port (`eef6ca4`, `69f1637`).
- **Hidden magazine/consumable counters and visible totals** — extra Glock
  magazines, syringes and flares are tracked while HUD/WpnInfo shows effective
  totals (`8da69c5`); hidden Glock boxes and dual-wield HUD (`5608b8b`,
  `5eadb76`).
- **Notes system** — note reading, lower-case note text, upper-left close
  control (`f24ef9c`), and note close bounds; computer-note close anchor
  (`6515cf2`).
- **Panel/controller input gate** — client movement/look input is suppressed
  while CoF panels are open (`d65fb75`); `+attack` clip behavior is gated while
  panels are visible.
- **Pager cursor and inventory controller path** — controller input and panel
  cursor handling for the ported inventory/pager UI.
- **Cafe monitor focus** — first USE focuses the user-name field
  (`1d1d3da`).
- **Clothes menu** — aligned rows, scale-aware layout, and Close command path
  (`b699487`).
- **Save-path fix** — tape-recorder saves queue the engine save command
  (`91c1923`).
- **Dual-wield reload + save/load HUD** — reload restores ammo for either hand,
  consumes hidden magazines before visible reserve, keeps the visible carry
  cap, and persists through save/load (`2285761`).
- **Syringe drop/re-pick fix** — dropping removes one visible+hidden syringe,
  promotes hidden to visible, and only destroys at 0/0 (`df8efc3`).
- **Windows WAV fixing** and the CoF:Enhanced ABI profile
  (`9875dde`, `aeff856`).

### Features merged via `4d3506e` (merge commit `14c88d7`)

- **M16 / AR-15 fire-mode overlay** (`13bb34f`, `feat/remake-m16-mode-overlay`)
  — shows `BURST` / `SINGLE` above the Remake HUD ammunition box for the M16
  only; MP5 `AUTO` and Classic HUD are unchanged. Single-player only.
- **Doors directional-sibling fix (#25/#26)** (`e8aad8a`) — when the selected
  `inter_door`'s target marker is on the player's side, `CInterDoor::Use`
  delegates to the reciprocal opposite-side door, respecting that door's
  lock/master/disabled/use-delay state. Opposite-side markers, non-paired
  doors, and long-distance teleports keep existing behavior.
- **Ambient removal cleanup (#30)** (`e8aad8a`) — `CAmbientGeneric::UpdateOnRemove`
  stops origin/play-from/from-player ambient sounds on removal.
- **Virtual `UpdateOnRemove` cleanup (`da50582`)** — makes
  `CBaseEntity::UpdateOnRemove` virtual so `UTIL_Remove`/killtarget dispatches
  derived cleanup for `CAmbientGeneric`, SawRunner, ChainsawBoss, SawCrazy,
  CrazyBitch, and related entities. This also resolves the #29 Saxon Avenue /
  Sewer Tunnel (`c_hamn`) gate-end removal of `sawrunner22`; no separate #29
  code change is required.
- **Labyrinth minimap overlay** (`4d3506e`, `feat/labyrinth-minimap-20261230`)
  — upper-right minimap for **`c_subwaysick2`** (“You Will Not Survive”):
  - embedded BSP-derived 192 × 239 mask/67 rectangles; no game textures or
    wall-map art are included;
  - includes the entry corridor, the complete right-side maze loop (floor
    extends to x=1608; data bounds x[-2260,1620], y[-3590,1040]), and a static
    EXIT marker at (-809, 684);
  - tracks `gHUD.m_vecOrigin` and view yaw with a dot/facing arrow;
  - hidden in other maps, upper rooms/post-maze areas, Classic HUD,
    dead/intermission/hidden-HUD states, cutscene cameras, and VGUI/controller
    panels;
  - client cvar `rc_labyrinth_map` (default `1`, `FCVAR_ARCHIVE`) and command
    `rc_labyrinth_map_toggle`;
  - single-player and Remake HUD only; no engine/VGUI/MainUI edits.

### Not included

- No game assets: maps, models, sounds, textures, sprays, or other Cry of Fear
  content.
- No CoF:Enhanced engine, VGUI, MainUI, or other Enhanced binaries/source.
- No retail `hl.dll` / `client.dll` binaries and no saves.
- No diagnostic test-hook builds. The `rcnh_test_*` hooks are test-only and
  must be built with `RCNH_SERVER_TEST_HOOKS=ON` for mirror testing only; never
  release a hook-enabled pair.

The minimap data header is generated geometry derived from the local
`c_subwaysick2.bsp`; it contains no original game art.

## Requirements

- **Game:** Steam Cry of Fear 1.6.
- **Runtime:** CoF:Enhanced **0.4.0-test4** (engine stamp
  `cofenhanced 0.4.0-test4 (m10, 409c69d)`); ABI-specific — do not mix with
  retail or another Enhanced build.
- **Compiler/toolchain:** Visual Studio 2022 Build Tools, MSVC 14.44
  (toolset 14.44 / MSVC 19.44), x86 target; CMake with NMake Makefiles.
- **Python:** Python 3.10 with `pefile` and `capstone` for the ABI/import
  validation helpers.
- **Build option:** `-DCOF_ENHANCED_ABI=ON` (`COF_ENHANCED_ABI=1`).
- **Runtime flags supplied by `CoFLaunchApp.exe`:** `-game cryoffear`,
  `-cof-pmove-legacy`, `+set cof_save_root_compat 1`. The PMove offsets in the
  ABI profile match the `-cof-pmove-legacy` view.

### ABI profile (CoF:Enhanced 0.4.0-test4)

| Type / member | Expected |
|---|---:|
| `sizeof(entvars_t)` | 680 |
| `sizeof(edict_t)` (stride) | 812 (0x32C) |
| `sizeof(usercmd_t)` | 52 |
| `sizeof(clientdata_t)` | 476 |
| `sizeof(weapon_data_t)` | 88 |
| `offsetof(playermove_t, numtouch)` | 283792 |
| `offsetof(playermove_t, PM_Info_ValueForKey)` | 324952 |
| `offsetof(playermove_t, PM_PlayerTrace)` | 324996 |
| `offsetof(playermove_t, memfgets)` | 325040 |
| `offsetof(playermove_t, runfuncs)` | 325044 |
| `sizeof(playermove_t)` | 325076 |
| `sizeof(local_state_t)` | 6448 |

The compile-time fixture is
`dlls/cof_enhanced_abi_fixture.cpp`; an ABI mismatch fails the server build.
Detailed offsets are recorded in the workspace ABI profile notes.

## Build

The release builds use a sanitized `PATH` and a 32-bit MSVC environment. Local
workspace helper scripts wrap the same commands:

```bat
rem from the workspace helper directory
configure-sdk.bat
build-sdk.bat
build-sdk-client.bat
```

`configure-sdk.bat` defaults to `BUILD_CLIENT=OFF`; for a matched pair configure
with both targets enabled (extra arguments are passed through), and build both
targets:

```bat
configure-sdk.bat -DBUILD_CLIENT=ON -DBUILD_SERVER=ON -DRCNH_RETAIL_CLIENT_COMPAT=OFF -DRCNH_SERVER_TEST_HOOKS=OFF
build-sdk.bat
build-sdk-client.bat
```

Equivalent CMake commands from an x86 VS2022 developer prompt:

```bat
cmake -S <repo> -B <build> -G "NMake Makefiles" ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DBUILD_CLIENT=ON -DBUILD_SERVER=ON ^
  -DCOF_ENHANCED_ABI=ON ^
  -DGAMEDIR=stage -DSERVER_INSTALL_DIR=. ^
  -DRCNH_RETAIL_CLIENT_COMPAT=OFF ^
  -DRCNH_SERVER_TEST_HOOKS=OFF

cmake --build <build> --target server
cmake --build <build> --target client
```

Outputs are the server `hl.dll` and client `client.dll` (plus any local
FreeVGUI link dependency inside the client build). Always rebuild **both**
targets as a matched release pair when shared headers, ABI, or branch state
changes. Never mix a client from one branch/build with a server from another.
The helper scripts are maintainer workspace tools and are not required to be
tracked in this source repository.

## Install and rollback

1. Back up the retail pair from `cryoffear\cl_dlls\`:
   - `hl.dll`: `0036B91C01E92ED205513F52563053A55A66A32D257EFB5F476B8F1F3DDE0E63`
   - `client.dll`: `D2A04641B301804F6F449AA68265042B13ADC360925B80033D417EC9F38C9C00`
2. Stage a hook-free matched pair into `cryoffear\cl_dlls\`:
   - current installed **LabyrinthMap**: client
     `6C4E4C3E639AF830C5FE04A2113900C2E8AAB86F5E5325A9DF458E3A32BCD62E` +
     server
     `8538F4BB952EAB39E71C1241EA37491BE25D52344AD96C3CF00CEEAFE1BA9BDC`;
   - hook-free **PreM16Overlay** baseline: client
     `C7E5413D2EE501FE104B361A1842E6FCD9F82AA70125CD8C3DB2044AF988F36F` +
     server
     `C57FAD4A20490D7705A55A02C60AAF4F46867D10D8D0F52FDCD25C39AE24A9D7`.
3. Verify SHA-256 after staging. Do not run Steam “Verify Integrity of Game
   Files” while testing: it restores the retail DLLs and interrupts the test.

### Rollback pairs

| Pair | Purpose | client.dll | hl.dll |
|---|---|---|---|
| **LabyrinthMap** | current installed | `6C4E4C3E639AF830C5FE04A2113900C2E8AAB86F5E5325A9DF458E3A32BCD62E` | `8538F4BB952EAB39E71C1241EA37491BE25D52344AD96C3CF00CEEAFE1BA9BDC` |
| **PreLabyrinthMap** | rollback to DoorsSounds | `2A33F80A482CE40A523AAF2C341437A510000D108E0ECB0DA62667B5F684F081` | `FC6C423B0E7D704DEF141E91DB08711081819C0182B05F8DE66FF1C5EDC140F8` |
| **PreDoorsSounds** | rollback to M16 overlay | `42A965074C1AF02AACD1047960687D468799D4A2403CF0D32BCD17115F2D03A5` | `C57FAD4A20490D7705A55A02C60AAF4F46867D10D8D0F52FDCD25C39AE24A9D7` |
| **PreM16Overlay** | older hook-free rollback | `C7E5413D2EE501FE104B361A1842E6FCD9F82AA70125CD8C3DB2044AF988F36F` | `C57FAD4A20490D7705A55A02C60AAF4F46867D10D8D0F52FDCD25C39AE24A9D7` |
| **PreSyringeFix** | older 2b rollback | `1DEC66E0D4D13F9EA0E7083FCC2D7DE26FA295227283E361AD312143C97BE215` | `13769548508009B516679190613F2BAF8A05FE26D588066EA6F6B489BA1A37FA` |
| **Pre2b** | older accepted pair | `6C93AF9D31870A729896BCB59F41C8E24FF84CBCAE3A226E33096B63D6970DF3` | `7EED93DB538901BA53BD97B7FD0904DCFF65E4F4C627BEDECDE54FA0D884806A` |

The local pair switcher copies both DLLs together and verifies both hashes.
Do not stage diagnostic/test-hook pairs as release builds.

## Branch and commit summary

Base branch `mod/foodbar-expanded-inventory` (first push at `df8efc3`):

| Commit | Summary |
|---|---|
| `df8efc3` | Syringe drop/re-pick count fix |
| `2285761` | Dual-wield reload ammo restoration + hidden-first/save-load behavior |
| `8da69c5` | Hidden extra count display (visible effective totals) |
| `b699487` | Clothes menu layout/Close |
| `6515cf2` | Computer-note close anchor; Windows cutscene Enter polling |
| `1d1d3da` | Cafe monitor first-field focus |
| `5eadb76` | Save-restore WpnInfo resend; test-only Doctor hooks |
| `5608b8b` | Dual-wield HUD magazines, hidden Glock boxes, panel attack gate |
| `f24ef9c` | Note close control upper-left |
| `ae82999` | Earlier note close upper-right (superseded) |
| `02e7340` | Note close layout, monster sound cleanup, Doctor health traces |
| `d65fb75` | Suppress client movement/look while panels open |
| `91c1923` | Queue engine save command for tape-recorder saves |
| `9875dde` | Windows WAV fixing; remaining-check server hooks |
| `eef6ca4` | 18-slot client inventory/pager/notes port |
| `2679cbc` | MSVC build compatibility for unmodified CoF client |
| `69f1637` | ReCoF inventory, hidden ammo, notes server logic |
| `aeff856` | CoF:Enhanced ABI profile + smoke markers |

Feature branches:

| Commit | Branch | Summary |
|---|---|---|
| `13bb34f` | `feat/remake-m16-mode-overlay` | M16 Remake HUD BURST/SINGLE overlay |
| `e8aad8a` | `fix/doors-ambient-20261230` | Paired inter-door direction + ambient stop on removal |
| `da50582` | `fix/doors-ambient-20261230` | Virtual `UpdateOnRemove` cleanup dispatch (ambient/SawRunner/Chainsaw/CrazyBitch) |
| `4d3506e` | `feat/labyrinth-minimap-20261230` | Labyrinth minimap overlay for `c_subwaysick2` |
| `23266fb` | `fix/citem-staircase-drop` | Unused CItem staircase retry; closed no-fix, not in any release pair |

`da50582` resolves the Saxon Avenue / Sewer Tunnel (`c_hamn`) gate-end
SawRunner removal: `trigger_once *63` → `multikillss` → `killsawrunner22` →
`UTIL_Remove` → `CSawrunner::UpdateOnRemove` stops the chainsaw loop. The
earlier `c_city2` Ronald Street plan was a different scene and was not staged.

## Licensing and attribution

- This source port follows the upstream **hlsdk-portable** project and its
  GPL-compatible source-port terms; retain the repository `LICENSE` and
  upstream notices/credits. The first push contains source code only.
- Cry of Fear and its assets belong to **Team Psykskallar**. This repository
  redistributes **no** Cry of Fear maps, models, sounds, textures, or other
  game assets.
- CoF:Enhanced is a separate community project; this repository is not
  affiliated with or endorsed by Team Psykskallar, the CoF:Enhanced authors, or
  Valve.

## Known limitations and deferred/upstream items

- **ENHANCED HUD issues (#32/#37, #33/#34)** — upstream/enhanced HUD scope.
- **Cutscene matrix (#1/#8 skip-intro inversion; #4/#6/#7 cutscene
  sequence)** — not reproduced/working as a port-owned fix; upstream/triage.
- **Lighting (#14/#15/#16)** — ENHANCED/upstream lighting subsystem, not ported
  here.
- **#41/#42 `_Mem_Alloc` crash draft** — WAITING for the reporter's screenshot
  and exact `C:\LLM\...\filesystem\io.c:51` stack/path text; not filed.
- **#9 dark viewmodels** — original CoF behavior under the shared Enhanced
  engine, not a port regression.
- **#31 ladder climb-down doubled sound** — deferred; animation/event-stream
  issue with no port-owned duplicate.
- **#12 cafe click-out typing limitation** — TAB workaround accepted.
- **#18 ADS rebind moves right-hand use to MOUSE3** — MOUSE3 or gamepad L1
  workaround; upstream ENHANCED behavior.
- **#23 double pickup** — clarified/not a bug.
- **#24 Office Complex staircase dropped item** — closed as no-fix after the
  user observed only the spade key item falls through and declined the CItem
  retry fix; `fix/citem-staircase-drop` remains unused.
- **#25/#26 paired-door direction and #30 ambient removal** — implemented and
  mirror-verified on `fix/doors-ambient-20261230`; retained in the
  LabyrinthMap pair. Real-install confirmation is tracked in the local delivery
  report.
- **#29 Saxon Avenue SawRunner gate removal** — resolved by the existing
  virtual `UpdateOnRemove` cleanup (`da50582`); no separate code change/pair.
- **#31** deferred as above; no new features or co-op work are planned.
- **Real-install status:** the current installed pair is LabyrinthMap
  (`6C4E…` / `8538…`); a full restart is required to test it. Keep
  `PreLabyrinthMap` as the rollback.

**Source-only repository:** the GitHub push must never include binaries,
saves, or game assets. The only tracked binary build-tool file is
`android/gradle/wrapper/gradle-wrapper.jar` (not a game asset).
