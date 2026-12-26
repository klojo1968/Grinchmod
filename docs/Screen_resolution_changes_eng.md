# Summary of Grinchmod Patches (Enemy Territory)

This document contains an overview of all changes from the analyzed patch files, grouped by goal.

---

## 1. Overview of Added CVARs

| CVAR | Default | Range / Values | Archive | Description |
| :--- | :---: | :--- | :---: | :--- |
| `cg_fixedAspect` | `1` | `0` (off) / `1` (on) | Yes | Preserves the correct aspect ratio (4:3) for HUD, menus, and scopes on widescreen monitors, and calculates a proper Hor+ Field of View (FOV). |
| `ui_textScale` | `1` | `0.8` – `1.3` | Yes | Adjusts the text size in menus (in the menu: Small `0.85`, Normal `1`, Large `1.15`, Extra Large `1.3`). |
| `ui_fontSet` | `""` | Max. 8 alphanumeric characters | Yes | Loads an alternative font set via the prefix `fonts/<set>_ariblk_*` and `<set>_courbd_*` (e.g., `dejavu`). |
| `cg_hudTextScale` | `1` | `0.75` – `1.5` | Yes | Scales in-game HUD text (chat, HP, XP, ammo, popups, round timer, FPS, demo recording, center messages, and crosshair names). |
| `cg_ttfText` | `1` | `0` (bitmap) / `1` (TTF) | Yes | Draws scoreboard and overlay text using the fixed-width menu font (`limboFont2`) instead of the old bitmap characters. |
| `cg_overlayTextScale` | `1` | `0.7` – `1.3` | Yes | Adjusts the font size of scoreboard and overlay text (requires `cg_ttfText 1`). Above `1.1`, letters only grow in height to prevent overlap. |
| `cg_messageTextScale` | `1` | `0.5` – `1.5` | Yes | Scales the text of Limbo, follow, spectator, warmup, and vote messages toward their anchor point. |

*(Additionally, existing engine cvars such as `cg_fov`, `r_customwidth`, and `r_customheight` are linked to the menus, and `r_oldCustomWidth`/`r_oldCustomHeight` are used for recovery when switching resolutions.)*

---

## 2. Changes by Goal

### A. Widescreen Support & High Resolutions
**Goal:** Make the game, HUD, 3D camera, and menus scale properly on widescreen displays (16:9 / 16:10) without stretching, plus add modern resolutions to the menu.

* **Modified files & functions:**
  * `GameInterfaces/ET/etmain/make-pak2.sh`: Adds `options_system.menu`, `profile_create.menu`, and `profile_create_initial.menu` to `pak2.pk3`.
  * `GameInterfaces/ET/etmain/ui/options_system.menu`, `profile_create.menu`, `profile_create_initial.menu`: Adds resolutions (`1280*720` [100], `1920*1080` [101], `1920*1200` [102], `2560*1440` [103]) and adds a "DISPLAY" section to `options_system.menu` with `cg_fixedAspect`, `cg_fov`, and `ui_textScale`.
  * `GameInterfaces/ET/src/cgame/cg_drawtools.c` & `cg_local.h`:
    * `CG_UpdateScreenScale()`: Calculates uniform scaling (`screenXScale`, `screenYScale`) and horizontal margin (`screenXBias`).
    * `CG_SetScreenAnchor()` / `CG_ScreenXOffset()`: Determines whether 2D elements are aligned left (`ANCHOR_LEFT`), centered (`ANCHOR_CENTER`), or right (`ANCHOR_RIGHT`).
    * `CG_ScaleFrom640()`: Scales without bias (for elements around the center such as the crosshair).
    * `CG_DrawSideBars()`: Draws black sidebars outside the 4:3 area (for scopes/binoculars).
    * `CG_AdjustFrom640()`, `UI_DrawBannerString2()`, `UI_DrawProportionalString2()`: Updated for `CG_ScreenXOffset()`, while full-screen fades continue to span the entire screen.
  * `GameInterfaces/ET/src/cgame/cg_draw.c`:
    * Applies anchor points in `CG_DrawUpperRight()`, `CG_DrawDisconnect()`, `CG_DrawPlayerStatus()`, `CG_DrawPlayerStats()`, and `CG_Draw2D()`.
    * Adds sidebars in `CG_DrawWeapReticle()` and `CG_DrawBinocReticle()`.
    * Uses `CG_ScaleFrom640()` in `CG_DrawCrosshair()` and `CG_DrawNoShootIcon()`.
    * Adjusts `CG_WorldToScreen()` and `CG_DrawActive()` for the new aspect ratio.
  * `GameInterfaces/ET/src/cgame/cg_commandmap.c`: Updates `CG_DrawGrid()` with `CG_ScreenXOffset()` and centers `CG_DrawExpandedAutoMap()`.
  * `GameInterfaces/ET/src/cgame/cg_view.c` & `cg_multiview.c`:
    * `CG_AspectFov()`: Newly added function that converts a 4:3 horizontal FOV to a wider horizontal FOV while preserving the vertical viewing angle. Applied in `CG_CalcFov()`, `CG_DrawSkyBoxPortal()`, and `CG_mvDraw()`.
    * `CG_DrawActiveFrame()`: Calls `CG_UpdateScreenScale()`; `CG_CalcVrect()` rounds the limbo width to an even number.
  * `GameInterfaces/ET/src/cgame/cg_sound.c`: `CG_SpeakerEditorDraw()` now uses `CG_ScaleFrom640()`.
  * `GameInterfaces/ET/src/cgame/cg_main.c`: Registers `cg_fixedAspect` and replaces direct scale calculations in `CG_LoadHudMenu()` and `CG_Init()` with `CG_UpdateScreenScale()`.
  * `GameInterfaces/ET/src/ui/ui_atoms.c`: `UI_AdjustFrom640()` uses `bias` (except for full-screen backgrounds/fades).
  * `GameInterfaces/ET/src/ui/ui_main.c`:
    * `UI_GlyphScale()`: Applies `ui_textScale` to all text measuring and drawing functions (`Text_Width_Ext`, `Multiline_Text_Width`, `Text_Height_Ext`, `Multiline_Text_Height`, `Text_Paint_Ext`, `Text_AutoWrap_Paint_Chunk`, `Text_PaintWithCursor`, `Text_Paint_Limit`).
    * `UI_UpdateScreenScale()` & `UI_DrawSideBars()`: Same widescreen scaling and black sidebars in menus.
    * `UI_RunMenuScript()`: Uses `BG_GetMenuVideoMode()` / `BG_SetMenuVideoMode()` and saves/restores `r_oldCustomWidth` and `r_oldCustomHeight`.
    * `UI_UpdateCvars()`: Calls `Menus_ResetTextExtents()` when `ui_textScale` changes.
  * `GameInterfaces/ET/src/ui/ui_shared.c` & `ui_shared.h`:
    * `BG_GetMenuVideoMode()` & `BG_SetMenuVideoMode()`: Translates menu IDs (`100`–`103`) to `r_mode -1` with `r_customwidth`/`r_customheight`.
    * `Menus_ResetTextExtents()`: Resets cached text dimensions after changing the font size.
    * `AdjustFrom640()`: Delegates to `CG_AdjustFrom640()` or `UI_AdjustFrom640()`.

---

### B. Custom Fonts & HUD Text Scale
**Goal:** Support for external TrueType font sets (including 2x HD fonts at screen heights $\ge 1000\text{ px}$) and making in-game HUD text scalable.

* **New & modified files:**
  * `Tools/make_fonts.py` *(new)*: Python script (using Pillow) to convert TrueType fonts into ET `.dat` files and 32-bit TGA texture pages in a `.pk3`.
  * `docs/fonts.md` *(new)*: Documentation for `ui_fontSet`, `cg_hudTextScale`, and the usage of `make_fonts.py`.
  * `src/ui/ui_fonts.h` *(new)*: Shared header with `Font_FileExists()` and `Font_Register()` for validating `ui_fontSet` and automatically selecting 2x HD fonts (`FONT_HD_HEIGHT 1000`).
  * `src/ui/ui_loadpanel.c` & `ui_local.h`: Adds `UI_LoadPanel_RegisterFonts()` to load the loading screen fonts via `Font_Register()`.
  * `src/ui/ui_main.c`: Adds `UI_RegisterSlotFont()` and `UI_ReloadFonts()` (manages up to 6 slots and automatically executes `vid_restart` if the renderer limit of 10 fonts is exceeded). Updates `Asset_Parse()` and `UI_UpdateCvars()`, and registers `ui_fontSet` and `cg_hudTextScale`.
  * `src/cgame/cg_main.c`: Adds `CG_RegisterHudFonts()` and reloads fonts when `ui_fontSet` changes in `CG_UpdateCvars()`.
  * `src/cgame/cg_draw.c` & `cg_local.h`:
    * `CG_HudTextScale()`, `CG_HudTextBegin()`, `CG_HudTextEnd()`: Helper functions to temporarily apply `cg_hudTextScale` in `CG_Text_Width_Ext()`, `CG_Text_Height_Ext()`, and `CG_Text_Paint_Ext()`.
    * `CG_DrawCrosshairText()`: New helper function so crosshair names remain anchored at the bottom.
    * Applied to: `CG_DrawFPS()`, `CG_DrawTimer()`, `CG_DrawTeamInfo()`, `CG_DrawCenterString()`, `CG_DrawCrosshairNames()`, `CG_DrawPlayerStatus()` (ammo), `CG_DrawPlayerStats()` (HP/XP), `CG_Draw2D()` (PM items and demo recording).

---

### C. Scoreboard and Overlay Text with Menu Font
**Goal:** Replace old bitmap characters (used in the scoreboard and overlays, among other places) with the sharper fixed-width menu font (`limboFont2`), so that they change along with `ui_fontSet`.

* **Modified files & functions:**
  * `docs/fonts.md`: Adds explanation for `cg_ttfText`.
  * `src/cgame/cg_drawtools.c`:
    * `CG_DrawCharFont()` *(new)*: Draws a single character from `limboFont2` within the existing cell width/height (falls back to bitmap if `cg_ttfText` is `0` or the glyph is missing).
    * `CG_DrawChar()` & `CG_DrawChar2()`: Call `CG_DrawCharFont()` first.
  * `src/cgame/cg_local.h`, `cg_main.c`, `src/ui/ui_main.c`: Declare and register `cg_ttfText`.

---

### D. Scaling of Scoreboard & Overlay Text
**Goal:** Make the font size of the text drawn by `CG_DrawCharFont()` adjustable without breaking the cell size (and thus column alignment).

* **Modified files & functions:**
  * `docs/fonts.md`: Documents `cg_overlayTextScale`.
  * `src/cgame/cg_drawtools.c`: `CG_DrawCharFont()` applies `cg_overlayTextScale` (`0.7` – `1.3`) to the drawing scale, capping the width at a maximum of `1.1` to prevent overlapping letters while keeping capital letters vertically centered.
  * `src/cgame/cg_local.h`, `cg_main.c`, `src/ui/ui_main.c`: Declare and register `cg_overlayTextScale`.

---

### E. Scaling of In-game Messages
**Goal:** Make the size of individual notifications (Limbo, follow, spectator, warmup, vote) scalable toward their own anchor point.

* **Modified files & functions:**
  * `docs/fonts.md`: Documents `cg_messageTextScale`.
  * `src/cgame/cg_drawtools.c` & `cg_local.h`:
    * `CG_MessageBegin(anchorX, anchorY)` & `CG_MessageEnd()` *(new)*: Set the temporary scale (`0.5` – `1.5`) and anchor point.
    * `CG_DrawChar()` & `CG_DrawChar2()`: Calculate the scaled position and dimensions relative to the anchor point.
    * `CG_DrawCharFont()`: Now accepts `float` instead of `int` for more accurate scaling.
  * `src/cgame/cg_draw.c`: `CG_Draw2D()` wraps `CG_DrawSpectator()`, `CG_DrawVote()`, `CG_DrawFollow()`, `CG_DrawWarmup()`, `CG_DrawSpectatorMessage()`, and `CG_DrawLimboMessage()` in `CG_MessageBegin()` / `CG_MessageEnd()`.
  * `src/cgame/cg_main.c` & `src/ui/ui_main.c`: Declare and register `cg_messageTextScale`.

---

### F. Custom Grinchmod Options Menu
**Goal:** Centralize all new widescreen, font, and text scaling settings in a separate submenu (`GRINCHMOD`) instead of the default system menu.

* **New & modified files:**
  * `etmain/make-pak2.sh`: Adds `ui/options.menu` and `ui/options_grinchmod.menu` to `pak2.pk3`.
  * `etmain/ui/menus.txt`: Loads `ui/options_grinchmod.menu`.
  * `etmain/ui/options.menu`: Increases the window size (`WINDOW_HEIGHT` from `152` to `176`) and adds the `GRINCHMOD` button.
  * `etmain/ui/options_grinchmod.menu` *(new)*: Contains three sections:
    * **DISPLAY:** `cg_fixedAspect`, `cg_fov`, `ui_textScale`
    * **FONT:** `ui_fontSet` (`Default` / `DejaVu`)
    * **IN-GAME TEXT:** `cg_hudTextScale`, `cg_messageTextScale`, `cg_overlayTextScale`, `cg_ttfText`
  * `etmain/ui/options_system.menu`: Removes the previously added `DISPLAY` section and reduces `WINDOW_HEIGHT` from `432` back to `376`.