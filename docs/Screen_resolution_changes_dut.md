# Samenvatting van Grinchmod Patches (Enemy Territory)

Dit document bevat een overzicht van alle wijzigingen uit de geanalyseerde patchbestanden, gegroepeerd per doel. 

---

## 1. Overzicht van Toegevoegde CVARs

| CVAR | Standaard | Bereik / Waarden | Archive | Beschrijving |
| :--- | :---: | :--- | :---: | :--- |
| `cg_fixedAspect` | `1` | `0` (uit) / `1` (aan) | Ja | Behoudt de juiste beeldverhouding (4:3) voor HUD, menu's en scopes op breedbeeldschermen, en berekent een correcte Hor+ Field of View (FOV). |
| `ui_textScale` | `1` | `0.8` – `1.3` | Ja | Past de grootte van tekst in de menu's aan (in het menu: Small `0.85`, Normal `1`, Large `1.15`, Extra Large `1.3`). |
| `ui_fontSet` | `""` | Max. 8 alfanumerieke tekens | Ja | Laadt een alternatieve font-set via het voorvoegsel `fonts/<set>_ariblk_*` en `<set>_courbd_*` (bijv. `dejavu`). |
| `cg_hudTextScale` | `1` | `0.75` – `1.5` | Ja | Schaalt in-game HUD-tekst (chat, HP, XP, munitie, popups, round timer, FPS, demo-recording, centre messages en crosshair-namen). |
| `cg_ttfText` | `1` | `0` (bitmap) / `1` (TTF) | Ja | Tekent scoreboard- en overlay-tekst met het fixed-width menu-font (`limboFont2`) in plaats van de oude bitmap-tekens. |
| `cg_overlayTextScale` | `1` | `0.7` – `1.3` | Ja | Past de lettergrootte aan van scoreboard- en overlay-tekst (vereist `cg_ttfText 1`). Boven `1.1` groeien de letters alleen nog in de hoogte om overlap te voorkomen. |
| `cg_messageTextScale` | `1` | `0.5` – `1.5` | Ja | Schaalt de tekst van Limbo-, follow-, spectator-, warmup- en vote-berichten richting hun ankerpunt. |

*(Daarnaast zijn bestaande engine-cvars zoals `cg_fov`, `r_customwidth` en `r_customheight` gekoppeld aan de menu's, en worden `r_oldCustomWidth`/`r_oldCustomHeight` gebruikt voor herstel bij het wisselen van resolutie).*

---

## 2. Wijzigingen per Doel

### A. Breedbeeld-ondersteuning & Hoge Resoluties
**Doel:** Het spel, de HUD, de 3D-camera en de menu's correct laten schalen op breedbeeldschermen (16:9 / 16:10) zonder uitrekking, plus het toevoegen van moderne resoluties aan het menu.

* **Aangepaste bestanden & functies:**
  * `GameInterfaces/ET/etmain/make-pak2.sh`: Voegt `options_system.menu`, `profile_create.menu` en `profile_create_initial.menu` toe aan `pak2.pk3`.
  * `GameInterfaces/ET/etmain/ui/options_system.menu`, `profile_create.menu`, `profile_create_initial.menu`: Voegt resoluties toe (`1280*720` [100], `1920*1080` [101], `1920*1200` [102], `2560*1440` [103]) en voegt een "DISPLAY"-sectie toe aan `options_system.menu` met `cg_fixedAspect`, `cg_fov` en `ui_textScale`.
  * `GameInterfaces/ET/src/cgame/cg_drawtools.c` & `cg_local.h`:
    * `CG_UpdateScreenScale()`: Berekent uniforme schaling (`screenXScale`, `screenYScale`) en horizontale marge (`screenXBias`).
    * `CG_SetScreenAnchor()` / `CG_ScreenXOffset()`: Bepaalt of 2D-elementen links (`ANCHOR_LEFT`), gecentreerd (`ANCHOR_CENTER`) of rechts (`ANCHOR_RIGHT`) worden uitgelijnd.
    * `CG_ScaleFrom640()`: Schaalt zonder bias (voor elementen rond het midden zoals het vizier).
    * `CG_DrawSideBars()`: Tekent zwarte zijbalken buiten het 4:3-gebied (voor scopes/verrekijker).
    * `CG_AdjustFrom640()`, `UI_DrawBannerString2()`, `UI_DrawProportionalString2()`: Aangepast voor `CG_ScreenXOffset()`, terwijl schermvullende fades over het hele scherm blijven lopen.
  * `GameInterfaces/ET/src/cgame/cg_draw.c`:
    * Past ankerpunten toe in `CG_DrawUpperRight()`, `CG_DrawDisconnect()`, `CG_DrawPlayerStatus()`, `CG_DrawPlayerStats()` en `CG_Draw2D()`.
    * Voegt zijbalken toe in `CG_DrawWeapReticle()` en `CG_DrawBinocReticle()`.
    * Gebruikt `CG_ScaleFrom640()` in `CG_DrawCrosshair()` en `CG_DrawNoShootIcon()`.
    * Past `CG_WorldToScreen()` en `CG_DrawActive()` aan voor de nieuwe beeldverhouding.
  * `GameInterfaces/ET/src/cgame/cg_commandmap.c`: Past `CG_DrawGrid()` aan met `CG_ScreenXOffset()` en centreert `CG_DrawExpandedAutoMap()`.
  * `GameInterfaces/ET/src/cgame/cg_view.c` & `cg_multiview.c`:
    * `CG_AspectFov()`: Nieuw toegevoegde functie die een 4:3 horizontale FOV omrekent naar een bredere horizontale FOV met behoud van verticale kijkhoek. Toegepast in `CG_CalcFov()`, `CG_DrawSkyBoxPortal()` en `CG_mvDraw()`.
    * `CG_DrawActiveFrame()`: Roept `CG_UpdateScreenScale()` aan; `CG_CalcVrect()` rondt de limbo-breedte af op een even getal.
  * `GameInterfaces/ET/src/cgame/cg_sound.c`: `CG_SpeakerEditorDraw()` gebruikt nu `CG_ScaleFrom640()`.
  * `GameInterfaces/ET/src/cgame/cg_main.c`: Registreert `cg_fixedAspect` en vervangt directe schaalberekeningen in `CG_LoadHudMenu()` en `CG_Init()` door `CG_UpdateScreenScale()`.
  * `GameInterfaces/ET/src/ui/ui_atoms.c`: `UI_AdjustFrom640()` gebruikt `bias` (behalve bij schermvullende achtergronden/fades).
  * `GameInterfaces/ET/src/ui/ui_main.c`:
    * `UI_GlyphScale()`: Past `ui_textScale` toe op alle tekstmeet- en tekenfuncties (`Text_Width_Ext`, `Multiline_Text_Width`, `Text_Height_Ext`, `Multiline_Text_Height`, `Text_Paint_Ext`, `Text_AutoWrap_Paint_Chunk`, `Text_PaintWithCursor`, `Text_Paint_Limit`).
    * `UI_UpdateScreenScale()` & `UI_DrawSideBars()`: Zelfde breedbeeldschaling en zwarte zijbalken in menu's.
    * `UI_RunMenuScript()`: Gebruikt `BG_GetMenuVideoMode()` / `BG_SetMenuVideoMode()` en bewaart/herstelt `r_oldCustomWidth` en `r_oldCustomHeight`.
    * `UI_UpdateCvars()`: Roept `Menus_ResetTextExtents()` aan als `ui_textScale` wijzigt.
  * `GameInterfaces/ET/src/ui/ui_shared.c` & `ui_shared.h`:
    * `BG_GetMenuVideoMode()` & `BG_SetMenuVideoMode()`: Vertaalt menu-ID's (`100`–`103`) naar `r_mode -1` met `r_customwidth`/`r_customheight`.
    * `Menus_ResetTextExtents()`: Reset gecachete tekstafmetingen na het wijzigen van de lettergrootte.
    * `AdjustFrom640()`: Delegeert naar `CG_AdjustFrom640()` of `UI_AdjustFrom640()`.

---

### B. Aangepaste Fonts & HUD-tekstschaal
**Doel:** Ondersteuning voor externe TrueType-fontsets (inclusief 2x HD-fonts bij schermhoogtes $\ge 1000\text{ px}$) en het schaalbaar maken van in-game HUD-tekst.

* **Nieuwe & aangepaste bestanden:**
  * `Tools/make_fonts.py` *(nieuw)*: Python-script (met Pillow) om TrueType-fonts om te zetten naar ET `.dat`-bestanden en 32-bit TGA-texturepages in een `.pk3`.
  * `docs/fonts.md` *(nieuw)*: Documentatie voor `ui_fontSet`, `cg_hudTextScale` en het gebruik van `make_fonts.py`.
  * `src/ui/ui_fonts.h` *(nieuw)*: Gedeelde header met `Font_FileExists()` en `Font_Register()` voor validatie van `ui_fontSet` en automatische selectie van 2x HD-fonts (`FONT_HD_HEIGHT 1000`).
  * `src/ui/ui_loadpanel.c` & `ui_local.h`: Voegt `UI_LoadPanel_RegisterFonts()` toe om de laadschermfonts via `Font_Register()` te laden.
  * `src/ui/ui_main.c`: Voegt `UI_RegisterSlotFont()` en `UI_ReloadFonts()` toe (beheert tot 6 slots en voert automatisch `vid_restart` uit als de renderer-limiet van 10 fonts wordt overschreden). Past `Asset_Parse()` en `UI_UpdateCvars()` aan en registreert `ui_fontSet` en `cg_hudTextScale`.
  * `src/cgame/cg_main.c`: Voegt `CG_RegisterHudFonts()` toe en herlaadt fonts wanneer `ui_fontSet` verandert in `CG_UpdateCvars()`.
  * `src/cgame/cg_draw.c` & `cg_local.h`:
    * `CG_HudTextScale()`, `CG_HudTextBegin()`, `CG_HudTextEnd()`: Hulpfuncties om `cg_hudTextScale` tijdelijk toe te passen in `CG_Text_Width_Ext()`, `CG_Text_Height_Ext()` en `CG_Text_Paint_Ext()`.
    * `CG_DrawCrosshairText()`: Nieuwe hulpfunctie zodat crosshair-namen met de onderkant vast blijven staan.
    * Toegepast op: `CG_DrawFPS()`, `CG_DrawTimer()`, `CG_DrawTeamInfo()`, `CG_DrawCenterString()`, `CG_DrawCrosshairNames()`, `CG_DrawPlayerStatus()` (ammo), `CG_DrawPlayerStats()` (HP/XP), `CG_Draw2D()` (PM items en demo recording).

---

### C. Scoreboard- en Overlay-tekst met Menu-font 
**Doel:** Oude bitmap-tekens (gebruikt in onder meer het scoreboard en overlays) vervangen door het scherpere fixed-width menu-font (`limboFont2`), zodat deze meeveranderen met `ui_fontSet`.

* **Aangepaste bestanden & functies:**
  * `docs/fonts.md`: Voegt uitleg voor `cg_ttfText` toe.
  * `src/cgame/cg_drawtools.c`:
    * `CG_DrawCharFont()` *(nieuw)*: Tekent één teken uit `limboFont2` binnen de bestaande celbreedte/hoogte (valt terug op bitmap als `cg_ttfText 0` is of de glyph ontbreekt).
    * `CG_DrawChar()` & `CG_DrawChar2()`: Roepen eerst `CG_DrawCharFont()` aan.
  * `src/cgame/cg_local.h`, `cg_main.c`, `src/ui/ui_main.c`: Declareren en registreren `cg_ttfText`.

---

### D. Schalen van Scoreboard- & Overlay-tekst 
**Doel:** De lettergrootte van de door `CG_DrawCharFont()` getekende tekst instelbaar maken zonder de celgrootte (en dus kolomuitlijning) te breken.

* **Aangepaste bestanden & functies:**
  * `docs/fonts.md`: Documenteert `cg_overlayTextScale`.
  * `src/cgame/cg_drawtools.c`: `CG_DrawCharFont()` past `cg_overlayTextScale` (`0.7` – `1.3`) toe op de teken-schaal, waarbij de breedte wordt begrensd op maximaal `1.1` om overlappende letters te voorkomen en hoofdletters verticaal gecentreerd blijven.
  * `src/cgame/cg_local.h`, `cg_main.c`, `src/ui/ui_main.c`: Declareren en registreren `cg_overlayTextScale`.

---

### E. Schalen van In-game Berichten 
**Doel:** De grootte van losse meldingen (Limbo, follow, spectator, warmup, vote) schaalbaar maken richting hun eigen ankerpunt.

* **Aangepaste bestanden & functies:**
  * `docs/fonts.md`: Documenteert `cg_messageTextScale`.
  * `src/cgame/cg_drawtools.c` & `cg_local.h`:
    * `CG_MessageBegin(anchorX, anchorY)` & `CG_MessageEnd()` *(nieuw)*: Stellen de tijdelijke schaal (`0.5` – `1.5`) en het ankerpunt in.
    * `CG_DrawChar()` & `CG_DrawChar2()`: Berekenen de geschaalde positie en afmetingen ten opzichte van het ankerpunt.
    * `CG_DrawCharFont()`: Accepteert nu `float` in plaats van `int` voor nauwkeurigere schaling.
  * `src/cgame/cg_draw.c`: `CG_Draw2D()` wikkelt `CG_DrawSpectator()`, `CG_DrawVote()`, `CG_DrawFollow()`, `CG_DrawWarmup()`, `CG_DrawSpectatorMessage()` en `CG_DrawLimboMessage()` in `CG_MessageBegin()` / `CG_MessageEnd()`.
  * `src/cgame/cg_main.c` & `src/ui/ui_main.c`: Declareren en registreren `cg_messageTextScale`.

---

### F. Eigen Grinchmod Optiemenu 
**Doel:** Alle nieuwe breedbeeld-, font- en tekstschaalinstellingen centraliseren in een apart submenu (`GRINCHMOD`) in plaats van het standaard systeemmenu.

* **Nieuwe & aangepaste bestanden:**
  * `etmain/make-pak2.sh`: Voegt `ui/options.menu` en `ui/options_grinchmod.menu` toe aan `pak2.pk3`.
  * `etmain/ui/menus.txt`: Laadt `ui/options_grinchmod.menu`.
  * `etmain/ui/options.menu`: Vergroot het venster (`WINDOW_HEIGHT` van `152` naar `176`) en voegt de knop `GRINCHMOD` toe.
  * `etmain/ui/options_grinchmod.menu` *(nieuw)*: Bevat drie secties:
    * **DISPLAY:** `cg_fixedAspect`, `cg_fov`, `ui_textScale`
    * **FONT:** `ui_fontSet` (`Default` / `DejaVu`)
    * **IN-GAME TEXT:** `cg_hudTextScale`, `cg_messageTextScale`, `cg_overlayTextScale`, `cg_ttfText`
  * `etmain/ui/options_system.menu`: Verwijdert de eerder toegevoegde `DISPLAY`-sectie en brengt `WINDOW_HEIGHT` terug van `432` naar `376`.