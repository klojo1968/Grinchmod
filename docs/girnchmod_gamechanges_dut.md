# Overzicht van `grinchmod-nitmod-combined.patch`

Deze patch voegt een reeks client-side HUD-verbeteringen, UI-uitbreidingen en server-side gameplay-/bewegingsinstellingen toe aan de game.

---

## 1. Gewijzigde bestanden & functies

| Bestand | Gewijzigde / toegevoegde functies & structs |
| :--- | :--- |
| `src/cgame/cg_draw.c` | **Nieuw:** `CG_DrawUpperRightText`, `CG_DrawClock`, `CG_DrawSpeed`<br>**Gewijzigd:** `CG_DrawUpperRight` |
| `src/cgame/cg_local.h` | `cgs_t` struct uitgebreid (bewegingsvelden), `extern vmCvar_t` declaraties |
| `src/cgame/cg_main.c` | Nieuwe client cvars gedeclareerd en toegevoegd aan `cvarTable` |
| `src/cgame/cg_predict.c` | **Gewijzigd:** `CG_PredictPlayerState` |
| `src/cgame/cg_servercmds.c` | **Gewijzigd:** `CG_ParseServerinfo` |
| `src/game/bg_pmove.c` | **Nieuw:** `PM_CheckDoubleJump`, `PM_DelayActive`<br>**Gewijzigd:** `PM_CheckProne`, `PM_AirMove`, `PM_GroundTrace`, `PM_CheckDuck`, `PM_WeaponUseAmmo` |
| `src/game/bg_public.h` | **Nieuw:** `PMF_DOUBLEJUMPED` flag, `pmext_t` timers (`crouchAllowedTime`, `standAllowedTime`), `pmove_t` velden |
| `src/game/g_active.c` | **Nieuw:** `G_SetMoveSettings`<br>**Gewijzigd:** `SpectatorThink`, `ClientThink_real` |
| `src/game/g_client.c` | **Gewijzigd:** `limbo`, `ClientConnect`, `ClientSpawn` |
| `src/game/g_cmds.c` | **Nieuw:** `G_IsClassDisabled`, `G_PushPlayer`<br>**Gewijzigd:** `Cmd_Kill_f`, `G_IsWeaponDisabled`, `Cmd_Team_f`, `Cmd_Activate2_f` |
| `src/game/g_combat.c` | **Gewijzigd:** `G_Damage` |
| `src/game/g_local.h` | `gclient_s` uitgebreid (`lasthurt_time`, `lastShoveTime`), `level_locals_t` (`axisArtyCounter`, `alliedArtyCounter`), prototype `G_DropLimboPacks`, `extern vmCvar_t` declaraties |
| `src/game/g_main.c` | Nieuwe server cvars in `gameCvarTable`<br>**Gewijzigd:** `G_UpdateCvars`, `BeginIntermission`, `CheckIntermissionExit`, `G_RunFrame` |
| `src/game/g_trigger.c` | **Gewijzigd:** `trigger_heal_think`, `SP_trigger_heal`, `trigger_ammo_think`, `SP_trigger_ammo` |
| `src/game/g_weapon.c` | **Nieuw:** `G_PackSinkDelay`, `G_DropLimboPacks`, `G_AvailableArty`, `G_AddArtyToCounters`<br>**Gewijzigd:** `Weapon_Medic`, `Weapon_MagicAmmo`, `Weapon_Engineer`, `G_AvailableAirstrikes`, `G_AddAirstrikeToCounters`, `Weapon_Artillery` |
| `src/ui/ui_main.c` | **Gewijzigd:** `UI_FeederItemText` (`SORT_CLIENTS`) |
| `src/ui/ui_shared.c` | **Nieuw:** `Script_ToggleCvarBit`, `Script_CondHideShow`, `ItemParse_bitflag`<br>**Gewijzigd:** `commandList`, `Item_CheckBox_HandleKey`, `Item_CheckBox_Paint`, `itemParseKeywords` |
| `src/ui/ui_shared.h` | `itemDef_s` uitgebreid met `bitflag` |

---

## 2. Wijzigingen per doel

### A. Client-side HUD (Klok & Snelheidsmeter)
* **Klok:** Toont de actuele systeemtijd rechtsboven in het scherm in 24-uurs- of 12-uursformaat, optioneel met seconden.
* **Snelheidsmeter:** Toont de huidige bewegingssnelheid van de speler (en optioneel de hoogst behaalde snelheid) in `UPS`, `KPH` of `MPH`, met een instelbare verversingsinterval.

### B. Beweging & Client-side Prediction
* **Server-naar-client synchronisatie:** De server stuurt bewegingsinstellingen door via de serverinfo-key `nr_move`. De client leest deze uit in `CG_ParseServerinfo` en geeft ze door aan `cg_pmove` zodat client-side prediction synchroon loopt met de server.
* **Double Jump:** Spelers kunnen in de lucht een tweede sprong maken (altijd of alleen tijdens het stijgen). Kost evenveel stamina als een normale sprong en reset bij landen.
* **Prone- & Crouch/Stand-vertraging:** Voegt optionele vertragingen toe tussen prone gaan, bukken en opstaan. `PM_DelayActive` voorkomt dat oude timestamps na een map restart problemen geven.
* **No Reload:** Vult het magazijn automatisch weer aan zodra het leeg is tijdens het schieten (als bit `1` van `g_noReload` actief is).

### C. Spelmechanieken & Combat
* **Shove (Duwen):** Alle spelers kunnen teamgenoten duwen via `activate2` (voor Covert Ops blijft uniform stelen van vijanden werken). Omhoog kijken geeft een verticale boost (tenzij `g_shoveNoZ` aanstaat).
* **Selfkill & Fear:** `/kill` kan worden uitgeschakeld of geblokkeerd binnen 3 seconden na schade. Als `g_fear` actief is, telt een selfkill kort na schade door een vijand als een kill voor die vijand.
* **Force Limbo Health & Spawn Invulnerability:** De drempelwaarde voor geforceerde limbo en de duur van spawn-bescherming zijn nu instelbaar via cvars.
* **Pakketten laten vallen in limbo:** Medics en Field Ops kunnen bij het ingaan van limbo automatisch health- of ammopacks laten vallen (max. 10). De zinktijd van packs is instelbaar (5–60 sec).
* **Dynamite, Cabinets & Intermission:** De timer voor dynamiet (5–60 sec), herlaadtijden van health-/ammokasten, intermission-duur en het vereiste percentage ready spelers zijn configureerbaar.
* **Gescheiden Airstrike- & Artillery-timers:** Airstrikes en artillery gebruiken nu aparte team-cooldown counters in plaats van één gedeelde counter.

### D. Team- & Wapenlimieten en Serverbeheer
* **Class- en wapenlimieten:** Limieten per team voor elke class (`team_maxSoldiers`, etc.) en voor zware wapens (`team_maxFlamers`, `team_maxMortars`, `team_maxMG42s`).
* **Panzer-restrictie:** Beperkt de Panzerfaust op basis van de teamgrootte ten opzichte van de helft van `g_maxclients`.
* **Minimale naamlengte:** Weigert spelers bij `ClientConnect` als hun naam te weinig zichtbare tekens bevat (spaties en kleurcodes tellen niet mee).

### E. UI-verbeteringen
* **Serverbrowser (bots apart weergeven):** Als een server het aantal menselijke spelers (`humans`) rapporteert, toont de serverbrowser bots apart als `humans(+bots)/maxclients`.
* **Bitflag-checkboxes & scriptcommando's:** Menu-items ondersteunen nu een `bitflag`-eigenschap voor checkboxes en de nieuwe scriptcommando's `togglecvarbit` en `condhideshow`.

---

## 3. Toegevoegde CVARs

### Client CVARs (`cgame`)
| CVAR | Default | Flags | Beschrijving |
| :--- | :--- | :--- | :--- |
| `cg_drawTime` | `1` | `CVAR_ARCHIVE` | Klok weergeven: `0` = uit, `1` = 24-uurs, `2` = 12-uurs. |
| `cg_drawTimeSeconds` | `0` | `CVAR_ARCHIVE` | Seconden tonen bij de klok (`0`/`1`). |
| `cg_drawspeed` | `0` | `CVAR_ARCHIVE` | Snelheidsmeter: `0` = uit, `1` = huidig, `2` = huidig + MAX. |
| `cg_speedunit` | `0` | `CVAR_ARCHIVE` | Eenheid: `0` = UPS, `1` = KPH, `2` = MPH. |
| `cg_speedinterval` | `100` | `CVAR_ARCHIVE` | Verversingsinterval van de snelheidsmeter in milliseconden. |

### Server CVARs (`game`)
| CVAR | Default | Flags | Beschrijving |
| :--- | :--- | :--- | :--- |
| `g_doubleJump` | `0` | `0` | `0` = uit, `1` = altijd in de lucht, `2` = alleen tijdens stijgen. |
| `g_DJHeight` | `1.4` | `0` | Hoogte-multiplier van de double jump t.o.v. `JUMP_VELOCITY`. |
| `g_noReload` | `0` | `0` | Bitflag (`1` = magazijn direct hervullen wanneer leeg). |
| `n_proneDelay` | `0` | `0` | Bitflag (`1` = 1750 ms prone delay i.p.v. 750 ms). |
| `n_crouchStandDelay` | `0` | `CVAR_ARCHIVE` | Vertraging in ms voordat je mag opstaan na bukken. |
| `n_standCrouchDelay` | `0` | `CVAR_ARCHIVE` | Vertraging in ms voordat je mag bukken na opstaan. |
| `nr_move` | `""` | `CVAR_SERVERINFO \| CVAR_ROM` | Alleen-lezen serverinfo-key die bewegingsinstellingen naar clients stuurt. |
| `g_shove` | `80` | `0` | Kracht waarmee spelers geduwd worden (`0` = uit). |
| `g_shoveNoZ` | `0` | `0` | `1` = schakelt verticale boost uit bij omhoog kijken tijdens duwen. |
| `g_forceLimboHealth` | `75` | `0` | Gezondheidsdrempel voor geforceerde limbo (positieve waarden worden negatief toegepast). |
| `g_dropHealth` | `0` | `0` | Aantal healthpacks dat een Medic laat vallen bij limbo (max. 10). |
| `g_dropAmmo` | `0` | `0` | Aantal ammopacks dat een Field Ops laat vallen bij limbo (max. 10). |
| `g_spawnInvul` | `3` | `0` | Duur van spawn-onkwetsbaarheid in seconden. |
| `team_maxSoldiers` | `-1` | `0` | Max. aantal Soldiers per team (`-1` = onbeperkt). |
| `team_maxMedics` | `-1` | `0` | Max. aantal Medics per team (`-1` = onbeperkt). |
| `team_maxEngineers` | `-1` | `0` | Max. aantal Engineers per team (`-1` = onbeperkt). |
| `team_maxFieldops` | `-1` | `0` | Max. aantal Field Ops per team (`-1` = onbeperkt). |
| `team_maxCovertops` | `-1` | `0` | Max. aantal Covert Ops per team (`-1` = onbeperkt). |
| `team_maxFlamers` | `-1` | `0` | Max. aantal Flamethrowers per team (`-1` = onbeperkt). |
| `team_maxMortars` | `-1` | `0` | Max. aantal Mortars per team (`-1` = onbeperkt). |
| `team_maxMG42s` | `-1` | `0` | Max. aantal Mobile MG42s per team (`-1` = onbeperkt). |
| `team_panzerRestriction` | `0` | `0` | Percentage van halve `g_maxclients` vereist voordat Panzerfaust beschikbaar is. |
| `g_slashKill` | `0` | `0` | Bitflag: `8` = `/kill` uitgeschakeld, `64` = geblokkeerd binnen 3 sec na schade. |
| `g_fear` | `2000` | `0` | Tijd in ms waarin een `/kill` na vijandelijke schade als kill voor die vijand telt (`0` = uit). |
| `n_minNameLength` | `0` | `CVAR_ARCHIVE` | Minimum aantal zichtbare tekens in spelernaam (excl. spaties en kleurcodes). |
| `n_medPackSinkDelay` | `30000` | `0` | Tijd in ms voordat medpacks wegzinken (geldig bereik: 5000–60000). |
| `n_ammoPackSinkDelay` | `30000` | `0` | Tijd in ms voordat ammopacks wegzinken (geldig bereik: 5000–60000). |
| `n_dynamiteTimer` | `30000` | `0` | Dynamiet-timer in ms (geclampt tussen 5000 en 60000). |
| `g_ammoCabinetTime` | `60000` | `0` | Regeneratie-interval van ammokasten in ms. |
| `g_healthCabinetTime` | `10000` | `0` | Regeneratie-interval van healthkasten in ms. |
| `g_intermissionTime` | `60` | `0` | Duur van intermission in seconden. |
| `g_intermissionReadyPercent` | `100` | `0` | Percentage ready spelers om intermission vroegtijdig te verlaten. |
| `team_airstrikeTime` | `10` | `0` | Cooldown-tijd voor airstrikes per team in seconden. |
| `team_artyTime` | `10` | `0` | Cooldown-tijd voor artillery per team in seconden. |