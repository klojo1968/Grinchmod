# Overview of `grinchmod-nitmod-combined.patch`

This patch adds a set of client-side HUD improvements, UI extensions, and server-side gameplay/movement settings to the game.

---

## 1. Modified Files & Functions

| File | Modified / Added Functions & Structs |
| :--- | :--- |
| `src/cgame/cg_draw.c` | **Added:** `CG_DrawUpperRightText`, `CG_DrawClock`, `CG_DrawSpeed`<br>**Modified:** `CG_DrawUpperRight` |
| `src/cgame/cg_local.h` | Extended `cgs_t` struct (movement fields), `extern vmCvar_t` declarations |
| `src/cgame/cg_main.c` | Declared new client cvars and registered them in `cvarTable` |
| `src/cgame/cg_predict.c` | **Modified:** `CG_PredictPlayerState` |
| `src/cgame/cg_servercmds.c` | **Modified:** `CG_ParseServerinfo` |
| `src/game/bg_pmove.c` | **Added:** `PM_CheckDoubleJump`, `PM_DelayActive`<br>**Modified:** `PM_CheckProne`, `PM_AirMove`, `PM_GroundTrace`, `PM_CheckDuck`, `PM_WeaponUseAmmo` |
| `src/game/bg_public.h` | **Added:** `PMF_DOUBLEJUMPED` flag, `pmext_t` timers (`crouchAllowedTime`, `standAllowedTime`), `pmove_t` fields |
| `src/game/g_active.c` | **Added:** `G_SetMoveSettings`<br>**Modified:** `SpectatorThink`, `ClientThink_real` |
| `src/game/g_client.c` | **Modified:** `limbo`, `ClientConnect`, `ClientSpawn` |
| `src/game/g_cmds.c` | **Added:** `G_IsClassDisabled`, `G_PushPlayer`<br>**Modified:** `Cmd_Kill_f`, `G_IsWeaponDisabled`, `Cmd_Team_f`, `Cmd_Activate2_f` |
| `src/game/g_combat.c` | **Modified:** `G_Damage` |
| `src/game/g_local.h` | Extended `gclient_s` (`lasthurt_time`, `lastShoveTime`), `level_locals_t` (`axisArtyCounter`, `alliedArtyCounter`), prototype `G_DropLimboPacks`, `extern vmCvar_t` declarations |
| `src/game/g_main.c` | Added new server cvars to `gameCvarTable`<br>**Modified:** `G_UpdateCvars`, `BeginIntermission`, `CheckIntermissionExit`, `G_RunFrame` |
| `src/game/g_trigger.c` | **Modified:** `trigger_heal_think`, `SP_trigger_heal`, `trigger_ammo_think`, `SP_trigger_ammo` |
| `src/game/g_weapon.c` | **Added:** `G_PackSinkDelay`, `G_DropLimboPacks`, `G_AvailableArty`, `G_AddArtyToCounters`<br>**Modified:** `Weapon_Medic`, `Weapon_MagicAmmo`, `Weapon_Engineer`, `G_AvailableAirstrikes`, `G_AddAirstrikeToCounters`, `Weapon_Artillery` |
| `src/ui/ui_main.c` | **Modified:** `UI_FeederItemText` (`SORT_CLIENTS`) |
| `src/ui/ui_shared.c` | **Added:** `Script_ToggleCvarBit`, `Script_CondHideShow`, `ItemParse_bitflag`<br>**Modified:** `commandList`, `Item_CheckBox_HandleKey`, `Item_CheckBox_Paint`, `itemParseKeywords` |
| `src/ui/ui_shared.h` | Extended `itemDef_s` with `bitflag` |

---

## 2. Changes by Purpose

### A. Client-side HUD (Clock & Speedometer)
* **Clock:** Displays the current system time in the upper-right corner in 24-hour or 12-hour format, optionally including seconds.
* **Speedometer:** Displays the player's current speed (and optionally the highest recorded speed) in `UPS`, `KPH`, or `MPH` with a configurable refresh interval.

### B. Movement & Client-side Prediction
* **Server-to-client sync:** The server publishes movement settings through the `nr_move` serverinfo key. Clients parse this in `CG_ParseServerinfo` and copy it to `cg_pmove` so prediction matches the server.
* **Double Jump:** Players can perform a second jump mid-air (anytime or only while rising). Uses the same stamina cost as a normal jump and resets upon landing.
* **Prone & Crouch/Stand Delays:** Adds optional delays for going prone, crouching, and standing up. `PM_DelayActive` ignores stale timestamps left over from a map restart.
* **No Reload:** Automatically refills the weapon clip when it hits zero while firing (when bit `1` of `g_noReload` is set).

### C. Gameplay Mechanics & Combat
* **Shove:** Any player can push a teammate via `activate2` (Covert Ops retain uniform stealing on enemies). Looking mostly upward grants a vertical boost unless `g_shoveNoZ` is enabled.
* **Selfkill & Fear:** `/kill` can be disabled completely or blocked within 3 seconds of taking damage. With `g_fear` active, a selfkill shortly after being damaged by an enemy credits the kill to that enemy.
* **Force Limbo Health & Spawn Invulnerability:** Both the forced-limbo health threshold and spawn protection duration are now configurable via cvars.
* **Limbo Pack Drops:** Medics and Field Ops can automatically drop health or ammo packs when entering limbo (up to 10). Pack sink delay is configurable (5–60 seconds).
* **Dynamite, Cabinets & Intermission:** Dynamite timer (5–60 sec), health/ammo cabinet regeneration intervals, intermission length, and the ready percentage required to exit intermission are configurable.
* **Separate Airstrike & Artillery Timers:** Airstrikes and artillery now use independent team cooldown counters instead of sharing one counter.

### D. Team/Weapon Limits & Server Administration
* **Class & Weapon Limits:** Per-team caps for each player class (`team_maxSoldiers`, etc.) and heavy weapons (`team_maxFlamers`, `team_maxMortars`, `team_maxMG42s`).
* **Panzer Restriction:** Blocks the Panzerfaust until the team reaches a configured ratio of half of `g_maxclients`.
* **Minimum Name Length:** Rejects connecting players whose name contains too few visible characters (spaces and color codes are excluded).

### E. UI Improvements
* **Server Browser (separate bot count):** When a server reports `humans`, the browser displays bots separately as `humans(+bots)/maxclients`.
* **Bitflag Checkboxes & Script Commands:** Menu items now support a `bitflag` property for checkboxes as well as the `togglecvarbit` and `condhideshow` script commands.

---

## 3. Added CVARs

### Client CVARs (`cgame`)
| CVAR | Default | Flags | Description |
| :--- | :--- | :--- | :--- |
| `cg_drawTime` | `1` | `CVAR_ARCHIVE` | Draw clock: `0` = off, `1` = 24-hour, `2` = 12-hour. |
| `cg_drawTimeSeconds` | `0` | `CVAR_ARCHIVE` | Show seconds on the clock (`0`/`1`). |
| `cg_drawspeed` | `0` | `CVAR_ARCHIVE` | Draw speedometer: `0` = off, `1` = current, `2` = current + MAX. |
| `cg_speedunit` | `0` | `CVAR_ARCHIVE` | Speed unit: `0` = UPS, `1` = KPH, `2` = MPH. |
| `cg_speedinterval` | `100` | `CVAR_ARCHIVE` | Speedometer update interval in milliseconds. |

### Server CVARs (`game`)
| CVAR | Default | Flags | Description |
| :--- | :--- | :--- | :--- |
| `g_doubleJump` | `0` | `0` | `0` = off, `1` = anytime in air, `2` = only while rising. |
| `g_DJHeight` | `1.4` | `0` | Double-jump height multiplier relative to `JUMP_VELOCITY`. |
| `g_noReload` | `0` | `0` | Bitflag (`1` = refill clip immediately when empty). |
| `n_proneDelay` | `0` | `0` | Bitflag (`1` = 1750 ms prone delay instead of 750 ms). |
| `n_crouchStandDelay` | `0` | `CVAR_ARCHIVE` | Delay in ms before standing up after crouching. |
| `n_standCrouchDelay` | `0` | `CVAR_ARCHIVE` | Delay in ms before crouching after standing up. |
| `nr_move` | `""` | `CVAR_SERVERINFO \| CVAR_ROM` | Read-only serverinfo key broadcasting movement settings to clients. |
| `g_shove` | `80` | `0` | Shove push strength (`0` = disabled). |
| `g_shoveNoZ` | `0` | `0` | `1` = disable vertical boost when looking up while shoving. |
| `g_forceLimboHealth` | `75` | `0` | Health threshold for forced limbo (positive values are negated). |
| `g_dropHealth` | `0` | `0` | Number of health packs dropped by a Medic entering limbo (max 10). |
| `g_dropAmmo` | `0` | `0` | Number of ammo packs dropped by a Field Ops entering limbo (max 10). |
| `g_spawnInvul` | `3` | `0` | Spawn invulnerability duration in seconds. |
| `team_maxSoldiers` | `-1` | `0` | Max Soldiers per team (`-1` = unlimited). |
| `team_maxMedics` | `-1` | `0` | Max Medics per team (`-1` = unlimited). |
| `team_maxEngineers` | `-1` | `0` | Max Engineers per team (`-1` = unlimited). |
| `team_maxFieldops` | `-1` | `0` | Max Field Ops per team (`-1` = unlimited). |
| `team_maxCovertops` | `-1` | `0` | Max Covert Ops per team (`-1` = unlimited). |
| `team_maxFlamers` | `-1` | `0` | Max Flamethrowers per team (`-1` = unlimited). |
| `team_maxMortars` | `-1` | `0` | Max Mortars per team (`-1` = unlimited). |
| `team_maxMG42s` | `-1` | `0` | Max Mobile MG42s per team (`-1` = unlimited). |
| `team_panzerRestriction` | `0` | `0` | Percentage of half `g_maxclients` required before Panzerfaust is allowed. |
| `g_slashKill` | `0` | `0` | Bitflag: `8` = disable `/kill`, `64` = block within 3 sec of taking damage. |
| `g_fear` | `2000` | `0` | Window in ms where `/kill` after enemy damage credits the enemy (`0` = off). |
| `n_minNameLength` | `0` | `CVAR_ARCHIVE` | Minimum visible characters in player name (excluding spaces and color codes). |
| `n_medPackSinkDelay` | `30000` | `0` | Time in ms before med packs sink (valid range: 5000–60000). |
| `n_ammoPackSinkDelay` | `30000` | `0` | Time in ms before ammo packs sink (valid range: 5000–60000). |
| `n_dynamiteTimer` | `30000` | `0` | Dynamite fuse timer in ms (clamped to 5000–60000). |
| `g_ammoCabinetTime` | `60000` | `0` | Ammo cabinet regeneration interval in ms. |
| `g_healthCabinetTime` | `10000` | `0` | Health cabinet regeneration interval in ms. |
| `g_intermissionTime` | `60` | `0` | Intermission duration in seconds. |
| `g_intermissionReadyPercent` | `100` | `0` | Percentage of ready players needed to exit intermission early. |
| `team_airstrikeTime` | `10` | `0` | Team airstrike cooldown in seconds. |
| `team_artyTime` | `10` | `0` | Team artillery cooldown in seconds. |