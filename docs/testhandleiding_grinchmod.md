# Testhandleiding: Grinchmod Patches & Menubestanden

Gebruik dit stappenplan om alle nieuwe functies uit de `grinchmod-nitmod-combined.patch`, de breedbeeld-/font-patches en de aangepaste menubestanden systematisch te testen.

---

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
  1. Open de resolutielijst in `options_system.menu`, `profile_create.menu` en `profile_create_initial.menu` en test de nieuwe resoluties (`1280*720` [100], `1920*1080` [101], `1920*1200` [102], `2560*1440` [103]).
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