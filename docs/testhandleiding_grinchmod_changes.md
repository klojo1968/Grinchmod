# Testhandleiding: Grinchmod Patches & Menubestanden

Gebruik dit stappenplan om alle nieuwe functies uit de `grinchmod-nitmod-combined.patch`, de breedbeeld-/font-patches, de aangepaste menubestanden, `grinchmod-bg-functions.patch`, `13-grinchmod-g-functions.patch`, `14-changes.patch` en `15_grinchmod-mapvote.patch` systematisch te testen.

## 1. HUD: Klok & Snelheidsmeter

* **Hoe te testen:**

  1. Zet `cg_drawTime 1`, daarna `2` en `0`. Test `cg_drawTimeSeconds 1`.

  2. Zet `cg_drawspeed 1` en `2`. Loop/spring rond en wissel `cg_speedunit` (`0`, `1`, `2`) en `cg_speedinterval` (bijv. `50` vs `500`).

* **Waar op te letten:**

  * Klok en snelheidsmeter overlappen niet met FPS of snapshot rechtsboven.

  * Bij ongeldige `cg_speedunit` (bijv. `5`) moet hij terugvallen op `UPS`.

  * `MAX` snelheid mag niet resetten tijdens het testen.

## 2. Beweging & Prediction (`nr_move`)

* **Double Jump (`g_doubleJump`, `g_DJHeight`):**

  * **Test:** Zet `g_doubleJump 1`, spring en druk in de lucht opnieuw op springen (ook tijdens het vallen). Zet daarna `g_doubleJump 2` en herhaal. Test verschillende waarden voor `g_DJHeight`.

  * **Let op:** De jump-knop moet eerst worden losgelaten voor de tweede sprong; stamina moet dalen zoals bij een gewone sprong; op de grond moet je opnieuw kunnen double-jumpen.

* **Prone- & Crouch/Stand-delays (`n_proneDelay`, `n_crouchStandDelay`, `n_standCrouchDelay`):**

  * **Test:** Zet `n_proneDelay 1` en ga snel achter elkaar prone. Zet `n_crouchStandDelay 500` en `n_standCrouchDelay 500`, en probeer snel te bukken/opstaan. Doe ook een `map_restart`.

  * **Let op:** Controleer of de beweging soepel voelt (geen rubberbanding dankzij `nr_move`-synchronisatie) en of er na een `map_restart` geen blijvende blokkade ontstaat.

* **No Reload (`g_noReload`):**

  * **Test:** Zet `g_noReload 1` en schiet een magazijn helemaal leeg.

  * **Let op:** Het magazijn moet direct op max terugspringen zonder herlaadanimatie.

## 3. Shove (Duwen)

* **Hoe te testen:** Richt op een teamgenoot op korte afstand (<96 units) en druk op `activate2`. Test ook met een Covert Ops richting een vijand en terwijl je omhoog kijkt (`g_shoveNoZ 0` vs `1`).

* **Waar op te letten:**

  * 500 ms cooldown tussen twee shoves.

  * Spelers met spawn-bescherming (`PW_INVULNERABLE`) mogen niet kunnen duwen.

  * Covert Ops moet bij vijanden nog steeds uniform kunnen stelen.

## 4. `/kill` & `g_fear`

* **Hoe te testen:**

  1. Zet `g_slashKill 8` en typ `/kill`.

  2. Zet `g_slashKill 64`, laat je raken door een speler en typ binnen 3 seconden `/kill` (en nogmaals na >3 seconden).

  3. Zet `g_slashKill 0` en `g_fear 2000`. Laat je raken door een vijand en doe direct `/kill`.

* **Waar op te letten:** Bots worden niet geblokkeerd door `g_slashKill`. Bij `g_fear` moet de vijand de kill krijgen in de killfeed.

## 5. Force Limbo, Spawn Invul & Limbo Packs

* **Hoe te testen:**

  * Pas `g_forceLimboHealth` aan (bijv. `50` en `-50`) en breng een speler onder die gezondheidswaarde.

  * Pas `g_spawnInvul` aan (bijv. `1` of `6`) en respawn.

  * Zet `g_dropHealth 3` (Medic) en `g_dropAmmo 3` (Field Ops) en ga dood/limbo tijdens `GS_PLAYING`.

  * Test `n_medPackSinkDelay` en `n_ammoPackSinkDelay` met geldige waarden (`5000`) en ongeldige waarden (`1000`, `90000`).

* **Waar op te letten:** Ongeldige zinktijden moeten terugvallen op 30 seconden. Maximaal 10 packs mogen worden gedropt.

## 6. Team-/Wapenlimieten & Naamlengte

* **Hoe te testen:**

  * Zet `team_maxMedics 1` en probeer met twee spelers in hetzelfde team Medic te worden.

  * Zet `team_maxFlamers 0`, `team_maxMortars 0`, `team_maxMG42s 0` en `team_panzerRestriction 50` (met een klein team).

  * Zet `n_minNameLength 5` en verbind met een naam als `^1a ^2b` (slechts 2 zichtbare tekens).

* **Waar op te letten:** Spelers met te korte naam worden geweigerd met een melding in de console/log. Bij een volle class blijft de vorige class behouden.

## 7. Dynamiet, Cabinets, Intermission & Arty/Airstrike

* **Hoe te testen:**

  * Zet `n_dynamiteTimer 10000` (en test ook `1000` / `99999` voor clamping). Plant dynamiet op een objective.

  * Zet `g_ammoCabinetTime 5000` en `g_healthCabinetTime 5000` en verbruik een kast.

  * Zet `g_intermissionTime 15` en `g_intermissionReadyPercent 50` en beëindig de ronde.

  * Zet `team_airstrikeTime 5` en `team_artyTime 20`. Gooi eerst een airstrike en daarna direct artillery.

* **Waar op te letten:**

  * Dynamiet-melding toont het werkelijke aantal seconden (geclampt tussen 5 en 60).

  * Intermission-countdown op de client klopt met `g_intermissionTime`.

  * Airstrike en artillery blokkeren elkaar niet meer.

## 8. UI & Serverbrowser

* **Hoe te testen:**

  * Open de serverbrowser bij een server met bots (die `humans` meestuurt) en controleer de spelerskolom.

  * Test in een custom `.menu`-bestand een checkbox met `bitflag`, en knoppen met `togglecvarbit <cvar> <mask>` en `condhideshow <group>`.

* **Waar op te letten:** Bots worden weergegeven als `humans(+bots)/maxclients`. De checkbox toont alleen de opgegeven bit(s) en `condhideshow` verbergt/toont de groep afhankelijk van de cvar-waarde.

## 9. Breedbeeldondersteuning & Resoluties

* **Hoe te testen:**

  1. Open de resolutielijst in `options_system.menu`, `profile_create.menu` en `profile_create_initial.menu` en test de nieuwe resoluties (`1280*720` \[100\], `1920*1080` \[101\], `1920*1200` \[102\], `2560*1440` \[103\]).

  2. Schakel `cg_fixedAspect` tussen `1` (aan) en `0` (uit) op een breedbeeldscherm (16:9 / 16:10).

  3. Pas `cg_fov` aan tussen `90` en `120` en controleer het zichtveld.

  4. Test een scope (sniper) en verrekijker, evenals de command map en schermvullende fades.

* **Waar op te letten:**

  * De 640×480-indeling van menu's en HUD behoudt de juiste 4:3-verhoudingen zonder uitrekking; alleen elementen die de volledige breedte beslaan vullen het scherm.

  * Zwarte zijbalken verschijnen buiten het 4:3-gebied bij scopes/verrekijkers, terwijl schermvullende fades wel het hele scherm bedekken.

  * Elementen zoals het vizier blijven rond het midden geschaald en zij-elementen lijnen correct uit (links, midden of rechts).

  * Bij wisselen of annuleren van een resolutie worden `r_oldCustomWidth` en `r_oldCustomHeight` correct hersteld.

## 10. Grinchmod Optiemenu (`options_grinchmod.menu`)

* **Hoe te testen:**

  1. Ga naar Options en open het nieuwe submenu **GRINCHMOD**.

  2. Controleer dat de oude **DISPLAY**-sectie is verwijderd uit Options → System (`options_system.menu`).

  3. Test alle besturingselementen in de drie secties van het Grinchmod-menu:

     * **DISPLAY:** `cg_fixedAspect`, `cg_fov`, `ui_textScale`.

     * **FONT:** `ui_fontSet` (`Default` / `DejaVu`).

     * **IN-GAME TEXT:** `cg_hudTextScale`, `cg_messageTextScale`, `cg_overlayTextScale`, `cg_ttfText`.

* **Waar op te letten:**

  * Wijzigingen worden direct toegepast; **Back** maakt ze niet ongedaan.

  * Het venster van `options.menu` (`WINDOW_HEIGHT` 176) en `options_system.menu` (`WINDOW_HEIGHT` 376) valt netjes binnen het scherm zonder afgesneden knoppen.

## 11. Aangepaste Fonts & Tekstschaling

* **Menutekst (`ui_textScale`):**

  * **Test:** Schakel tussen Small (`0.85`), Normal (`1`), Large (`1.15`) en Extra Large (`1.3`), zowel in front-end menu's als in in-game menu's.

  * **Let op:** Tekst moet direct meeschalen zonder de HUD te beïnvloeden. Controleer extra goed of lange labels op Extra Large niet buiten hun rect vallen of worden afgesneden.

* **Fontsets (`ui_fontSet`):**

  * **Test:** Wissel tussen standaard (`""`) en een alternatieve fontset (bijv. `dejavu`, max. 8 alfanumerieke tekens). Test indien mogelijk op een schermhoogte $\ge 1000\text{ px}$ voor automatische 2x HD-fonts.

  * **Let op:** Controleer of het laadscherm, de menu's en de HUD het nieuwe font laden zonder fouten (bij overschrijding van 10 fonts voert de game automatisch een `vid_restart` uit).

* **HUD-tekstschaal (`cg_hudTextScale`):**

  * **Test:** Varieer `cg_hudTextScale` tussen `0.75` en `1.5` en bekijk chat, HP, XP, munitie, popups, round timer, FPS, demo-recording, centre messages en crosshair-namen.

  * **Let op:** Crosshair-namen moeten met de onderkant op hun vaste positie blijven staan.

* **Scoreboard- & Overlay-tekst (`cg_ttfText`, `cg_overlayTextScale`):**

  * **Test:** Zet `cg_ttfText 1` vs `0` en pas `cg_overlayTextScale` aan tussen `0.7` en `1.3`.

  * **Let op:** Met `cg_ttfText 1` wordt `limboFont2` gebruikt (bij `0` of ontbrekende glyph valt hij terug op bitmap). Boven `1.1` mag de tekst alleen nog in de hoogte groeien om overlap tussen kolommen te voorkomen.

* **In-game Berichten (`cg_messageTextScale`):**

  * **Test:** Varieer `cg_messageTextScale` tussen `0.5` en `1.5` en bekijk Limbo-, follow-, spectator-, warmup- en vote-berichten.

  * **Let op:** De tekst moet netjes schalen richting het eigen ankerpunt.

## 12. Menubestanden & Verpakking (pk3)

* **Hoe te testen:**

  1. Test op een lokale server met `sv_pure 0`.

  2. Controleer dat alle gewijzigde en nieuwe `.menu`-bestanden (zoals `options.menu`, `options_grinchmod.menu`, `options_system.menu`, `profile_create.menu` en `profile_create_initial.menu`) zijn toegevoegd aan `etmain/make-pak2.sh` en in `pak2.pk3` zitten met behoud van de `ui/`-mapstructuur.

  3. Gebruik `/ui_load` in de console om front-end menu's opnieuw te laden en controleer de console.

* **Waar op te letten:**

  * Geen parseerfouten (parse errors) in de console.

  * Nieuwe menu's staan geregistreerd in `menus.txt` en hun `name` komt overeen met de `open`-opdracht.

  * Bij meerdere pk3's met hetzelfde bestand wint de pk3 die alfabetisch als laatste wordt gesorteerd.

## 13. Gedeelde `BG_`-functies (`grinchmod-bg-functions.patch`)

Deze patch voegt `bg_nitmod.c` en `bg_nitmod.h` (gereconstrueerd uit N!tmod 2.3.5) toe aan zowel `game` als `cgame`, en breidt `bg_animation.c` en `bg_public.h` uit.

* **Build & Compilatie:**

  * **Test:** Compileer zowel `qagame` als `cgame` via SCons (`SConscript.game`, `SConscript.cgame`) en/of Visual Studio (`game.vcxproj`, `cgame.vcxproj`).

  * **Let op:** Controleer dat `bg_nitmod.c` foutloos wordt meegecompileerd en gelinkt in beide modules, zonder ontbrekende symbolen of conflicten via `#include "bg_nitmod.h"` in `bg_public.h`.

* **Spelertellers (`PERS_GOOMBAS`, `PERS_BEST_SPREE`, `PERS_KILL_SPREE`):**

  * **Test:** Verifieer in code/tests dat `BG_AdjustGoombas`, `BG_GetStatGoombas`, `BG_SetStatGoombas`, `BG_GetStatBestSpree`, `BG_SetStatBestSpree`, `BG_AdjustKillSpree`, `BG_GetKillSpree` en `BG_SetKillSpree` de juiste `persistant[]`-slots (`13`, `14`, `15`) lezen en bijwerken.

  * **Let op:** `BG_GetStatGoombas` en `BG_GetStatBestSpree` moeten `0` teruggeven wanneer `ps == NULL`.

* **`.weap`-bestanden & Wapenconfiguratie (`BG_RegisterWeapon`):**

  * **Test:** Laad wapens met `BG_RegisterWeapon(weapon, force)` uit `weapons/<name>.weap` (of een aangepaste `bg_weaponScriptsDir`). Test ook alt-wapens (`WP_GARAND_SCOPE`, `WP_K43_SCOPE`, `WP_FG42SCOPE`, `WP_MOBILE_MG42_SET`) die `both_altweap` gebruiken, en het `newfmt`-formaat in `BG_ParseWeaponConfig`.

  * **Let op:**

    * Waarden uit `both` / `both_altweap` overschrijven correct `BG_Weapons[weapon]` en `ammoTableMP[weapon]`.

    * `yes`/`no`-velden (`HeadshotWeapon`, `DistanceFalloff`, `GibbingWeapon`, `velocity2spread`, `viewchange2spread`) worden correct omgezet naar `1` (yes), `2` (no) of `0` (unset).

    * Recoil-keys (`recoilDuration`, `recoilYaw`, `recoilPitch`) zetten `customRecoil` op `1`.

    * Bij syntaxfouten geeft `BG_RW_ParseError` een duidelijke `^1ERROR:`-melding met bestandsnaam en regelnummer in de console en geeft de handle netjes vrij.

* **Animaties (`bg_animation.c`):**

  * **Test:** Test `BG_AnimationForString` met een bestaande en een onbekende animatienaam, en `BG_AnimScriptCannedAnimation` op een levende speler versus een dode speler (`EF_DEAD`).

  * **Let op:** Onbekende animaties moeten een `ERR_DROP` veroorzaken met de animatienaam en groep. Bij `EF_DEAD` of een ontbrekend movetype moet `BG_AnimScriptCannedAnimation` `-1` teruggeven.

* **Bestandssysteem & Overige Hulpfuncties:**

  * **Test:** Controleer `BG_IsFile`, `BG_IsDirectory`, `BG_DeleteFile`, `BG_RenameFile` en `BG_BuildFilePath` op echte paden (buiten het virtuele bestandssysteem van de game), evenals `BG_TeamName`, `BG_ClassnameForNumber_Filename`, `BG_ClipVelocity`, `BG_GetFromTable`, `BG_GetPrimaryWeaponForPlayerState`, `BG_GetCharacterForPlayerstate` en `BG_StoreCampaignSave`.

  * **Let op:** `BG_BuildFilePath` mag geen dubbele `/` toevoegen als `dir` al eindigt op `/` of `\`. `BG_StoreCampaignSave` moet een geldig bestand schrijven dat overeenkomt met het formaat van `BG_LoadCampaignSave`.

## 14. Server-side `G_`-functies & `entitySound` (`13-grinchmod-g-functions.patch`)

Deze patch voegt `g_nitmod.c` en `g_nitmod.h` toe aan `qagame`, breidt `g_stats.c` en `g_utils.c` uit, en voegt het client-side commando `entitySound` toe aan `cg_servercmds.c`.

* **Build & Compilatie:**
  * **Test:** Compileer `qagame` via SCons (`SConscript.game`) en/of Visual Studio (`game.vcxproj`) en `cgame`.
  * **Let op:** `g_nitmod.c` moet foutloos compileren en linken via `#include "g_nitmod.h"` in `g_local.h`.

* **Lijken slepen (`g_dragCorpse`):**
  * **Test:** Roep `G_DragCorpse` aan met `g_dragCorpse 1` en `0` op een afstand tussen `40` en `85` units (en ook erbuiten, bijv. `< 40` of `> 85`).
  * **Let op:** Het lichaam mag alleen worden meegetrokken wanneer `g_dragCorpse` actief is en de afstand binnen `40`–`85` units ligt.

* **Servergeluiden (`entitySound`):**
  * **Test:** Verstuur geluiden via `G_EntitySound` en `G_EntitySoundNoCut` en controleer dat de client het `entitySound`-commando ontvangt en afspeelt.
  * **Let op:** `noCut` moet op `CHAN_AUTO` worden afgespeeld en `normal` op `CHAN_VOICE`. Ongeldige `entNum`-waarden (buiten `0` tot `MAX_GENTITIES - 1`) mogen het geluid niet afspelen.

* **XP-, Skill- & Killing Spree-functies:**
  * **Test:** Test `G_ResetXP`, `G_ClearXP`, `G_LoseSkillPointsExt`, `G_ReassignSkillLevel`, `G_UpdateKillingSpree` en `G_UpdateKillingSpreeForMapEnd`.
  * **Let op:**
    * `G_LoseSkillPointsExt` moet spelers ook een skill-level kunnen laten *dalen* (behalve in `GT_WOLF_LMS`).
    * Bij het eindigen van een kill spree (>4 kills) of death spree (<-9 deaths) moet de juiste chatmelding worden verstuurd en `PERS_BEST_SPREE` correct worden bijgewerkt.

* **Overige Hulpfuncties & Banners:**
  * **Test:** Test `G_PrintBanners` (met `g_msg1`, `g_msg2`, ...), `G_WeaponCanGib`, `G_SetIdentifyClient`, `G_TempTraceIgnoreBodies`, `G_GentitiesAvailable`, `G_FindMissileBis`, `G_RailBox`, `G_RemoveConfigstringIndex`, `G_InitRemappedShaders`, `G_TeamCountPlayers`, `G_ClassCount`, `G_GetEnemyPosition`, `G_HQSay`, `G_ClientSound`, `G_SHA1` en de tijd-hulpfuncties (`G_GetCurrentTime`, `G_GetDateAndTime`, `G_GetRealTime`).
  * **Let op:** `G_PrintBanners` moet terugspringen naar `g_msg1` zodra de eerstvolgende `g_msgN` leeg is. `G_WeaponCanGib` moet de `.weap` `GibbingWeapon`-waarde voorrang geven boven de standaard explosieven-check.

## 15. UI-aanpassingen & Limieten (`14-changes.patch`)

Deze patch breidt diverse UI-bestanden uit (`ui_atoms.c`, `ui_gameinfo.c`, `ui_loadpanel.c`, `ui_local.h`, `ui_main.c`, `ui_shared.c`, `ui_shared.h`, `ui_syscalls.c`).

* **Breedbeeld-let-op (`UI_AdjustFrom640`):**
  * **Let op:** In deze patch is `*x += uiInfo.uiDC.bias;` verwijderd uit `UI_AdjustFrom640()` in `ui_atoms.c`. Controleer op een breedbeeldscherm of de menu-uitlijning en klikgebieden nog correct werken zoals verwacht (zie ook sectie 9).

* **Sorteren van lijsten & verhoogde limieten:**
  * **Test:** Open de maplijst (`MAX_MAPS` verhoogd van `128` naar `512`), campaignlijst, modlijst, serverbrowser (`MAX_DISPLAY_SERVERS` van `2048` naar `4096`) en demolijst (`MAX_DEMOS` van `256` naar `512`).
  * **Let op:** Maps, campaigns en mods moeten alfabetisch gesorteerd zijn zonder invloed van kleurcodes (`Q_CleanStr`).

* **Download-voortgangsbalk op het laadscherm (`ui_loadpanel.c`):**
  * **Test:** Verbind met een server waarbij een bestand wordt gedownload (`cl_downloadName` gevuld).
  * **Let op:** De voortgangsbalk (`progressbar_back` / `progressbar`) en de tekst (`<downloaded>/<total>(<pct>%)`) moeten zichtbaar zijn en soepel oplopen.

* **Custom Binds & `Backspace` (`ui_shared.c`):**
  * **Test:** Bind een toets aan een custom commando in het controls-menu, bekijk wat `BindingFromName` toont wanneer er niets is gebonden, en wis een binding met `Backspace`.
  * **Let op:** Ongebonden commando's tonen `[<cvar>]` in plaats van `(???)`. `Backspace` moet zowel standaard- als custom bindings volledig wissen.

* **Profielconfig-backup (`Script_ExecWolfConfig`) & Crosshairs:**
  * **Test:** Controleer dat bij het laden van een profiel met `backup_<CONFIG_NAME>` de backup wordt teruggezet en verwijderd. Controleer ook dat `NUM_CROSSHAIRS` verhoogd is naar `16` en dat alle nieuwe cvars in `ui_main.c` (`cvarTable`) worden geregistreerd zonder waarschuwingen.

## 16. Map Voting (`15_grinchmod-mapvote.patch`)

Deze patch voegt een nieuw gametype `GT_WOLF_MAPVOTE` (`g_gametype 6`, "Map Voting") toe met server-side (`g_mapvote.c`) en client-side (`cg_mapvote.c`) ondersteuning.

* **Opstarten & Intermission-scherm:**
  * **Test:** Start de server met `g_gametype 6`. Speel een map uit (of forceer intermission).
  * **Let op:** Het laadscherm en de vote-lijst tonen `"Map Voting"`. Tijdens intermission opent de debriefing direct op het nieuwe vote-scherm (`dbMode 3`). Met de Next-knop moet je door alle 4 de debriefing-schermen kunnen bladeren.

* **Enkelvoudig vs. Gerangschikt stemmen (`g_mapVoteFlags`):**
  * **Test:**
    1. Zet `g_mapVoteFlags 0` (enkelvoudig): klik op een map om erop te stemmen.
    2. Zet `g_mapVoteFlags 1` (ranked): stem met keuze `1` (3 punten), `2` (2 punten) en `3` (1 punt) op drie verschillende maps. Probeer ook dezelfde map in twee vakjes te zetten.
  * **Let op:** De stemteller wordt periodiek bijgewerkt via `imvotetally`. Bij ranked voting moet dezelfde map in twee vakjes worden geweigerd met `"^3Can't vote for the same map twice"`. Bij meer dan 16 maps schakelt het scherm over op twee kolommen.

* **Mapselectie, Uitsluitingen & Wachtmodus:**
  * **Test:** Test `g_maxMapsVotedFor` (max. 32 getoond), `g_minMapAge`, `g_excludedMaps` (bijv. `:radar::goldrush:`), `g_mapVoteFlags 2` (wachten tot `g_intermissionReadyPercent` spelers hebben gestemd) en `g_mapVoteFlags 8` (geen shuffle).
  * **Let op:**
    * Uitgesloten maps en de net gespeelde map staan niet op het stembiljet.
    * Bij een gelijkspel wint de map die het langst geleden is gespeeld.
    * Als niemand stemt, wordt `nextmap` uitgevoerd.
    * Bij disconnect van een speler worden diens stemmen netjes verwijderd (`G_MapVoteRemove`).

* **Opslag (`mapvoteinfo.cfg`) & XP-reset (`g_resetXPMapCount`):**
  * **Test:** Controleer na het verlaten van intermission of `mapvoteinfo.cfg` is aangemaakt/bijgewerkt. Zet `g_resetXPMapCount 2` en rond twee maps af.
  * **Let op:** Statistieken (`times_played`, `last_played`, `total_votes`, `vote_eligible`) worden correct weggeschreven. Na `g_resetXPMapCount` maps wordt ieders XP gereset (`G_ClearXP`).