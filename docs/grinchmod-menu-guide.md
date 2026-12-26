# Grinchmod menu files: how to change them

This guide covers the `.menu` files in `GameInterfaces/ET/etmain/ui`. It is based on the menu parser (`src/ui/ui_shared.c`) and the macros (`etmain/ui/menumacros.h`) in this mod.

## 1. The files

| File | Purpose |
|---|---|
| `menus.txt` | Lists every menu that gets loaded. A menu missing from this list does not exist in game. |
| `global.menu` | Shared assets: fonts, cursor, sounds, fade settings. |
| `menudef.h` | Named constants such as `ITEM_TYPE_BUTTON`. |
| `menumacros.h` | Ready-made controls such as `BUTTON` and `YESNO`. |
| `main.menu`, `options_*.menu`, ... | Front-end menus. |
| `ingame_*.menu` | Menus opened during a match. |
| `wm_*.menu` | Quick chat and fireteam chat menus. |

Much of the in-game HUD is drawn by C code in `src/cgame`, not by menu files. To move health, ammo or the compass, edit `cg_draw.c`.

## 2. Workflow

1. Edit the `.menu` file in a plain text editor.
2. Package the changed files into a `.pk3` (a zip file), keeping the `ui/` folder inside it.
3. Put the pk3 in your mod folder.
4. Start the game, or type `/ui_load` in the console to reload the front-end menus.
5. Read the console for parse errors. Each usually names the file and line.

Tips:

- A pure server (`sv_pure 1`) only accepts files from matching pk3s. For testing, run your own server with `sv_pure 0`.
- When two pk3s hold the same file, the one that sorts later by name wins.
- `etmain/make-pak2.sh` packs only the files it names. The widescreen patch adds `options_system.menu`, `profile_create.menu` and `profile_create_initial.menu`. Add any other menu you change, or your change will not be in `pak2.pk3`.

## 3. Screen coordinates

Menus are laid out on a virtual screen **640 wide and 480 high**. `0 0` is the top left.

```
rect  x  y  width  height
```

A `menuDef` rect is a position on the screen. An `itemDef` rect is **relative to its menu**. An item at `6 32` in a menu at `16 16` appears at `22 48`.

With the widescreen patch, the 640×480 layout is centred on wide screens. Anything whose final position covers the full width (left edge at 0 or less, right edge at 640 or more) is stretched to fill the screen.

## 4. Structure of a menu

```c
#include "ui/menudef.h"

#define WINDOW_X      16
#define WINDOW_Y      16
#define WINDOW_WIDTH  300
#define WINDOW_HEIGHT 120
#define GROUP_NAME    "grpMyMenu"

#include "ui/menumacros.h"

menuDef {
    name       "my_menu"
    visible    0
    fullscreen 0
    rect       WINDOW_X WINDOW_Y WINDOW_WIDTH WINDOW_HEIGHT
    style      WINDOW_STYLE_FILLED

    onOpen { setcvar ui_example "0" }
    onESC  { close my_menu ; open options }

    WINDOW( "MY MENU", 90 )

    SUBWINDOW( 6, 32, WINDOW_WIDTH-12, 48, "SETTINGS" )
    YESNO( 8, 48, WINDOW_WIDTH-16, 10, "Draw Compass:", .2, 8, "cg_drawCompass", "Show the compass" )
    SLIDER( 8, 60, WINDOW_WIDTH-16, 10, "Volume:", .2, 8, "s_volume" .7 0 1, "Effects volume" )

    BUTTON( 6, WINDOW_HEIGHT-24, WINDOW_WIDTH-12, 18, "BACK", .3, 14, close my_menu ; open options )
}
```

To add it to the game:

1. Save it as `ui/my_menu.menu`.
2. Add `loadMenu { "ui/my_menu.menu" }` to `menus.txt`.
3. Add a button in an existing menu with the action `close options ; open my_menu`.

Define `WINDOW_X`, `WINDOW_Y`, `WINDOW_WIDTH`, `WINDOW_HEIGHT` and `GROUP_NAME` **before** including `menumacros.h`.

## 5. menuDef settings

| Setting | Meaning |
|---|---|
| `name "x"` | Name used by `open` and `close`. |
| `rect x y w h` | Position and size. |
| `visible 0/1` | Whether it shows without being opened. |
| `fullscreen 0/1` | Whether the menu covers the whole screen. |
| `style`, `border`, `borderSize` | Background and border type (section 9). |
| `backcolor`, `forecolor`, `bordercolor`, `outlinecolor` | Colours as `r g b a`, each 0 to 1. |
| `focuscolor`, `disablecolor` | Colours for focused and disabled items. |
| `background "shader"` | Background image. |
| `onOpen { }`, `onClose { }` | Scripts run on opening and closing. |
| `onESC { }`, `onEnter { }` | Scripts for the Escape and Enter keys. |
| `onTimeout { }` | Script run when the menu times out. |
| `fadeClamp`, `fadeCycle`, `fadeAmount` | Fade strength, interval and step. |
| `popup`, `modal`, `alwaysontop` | How the menu stacks and takes input. |
| `outOfBoundsClick` | Handles clicks outside the menu. |
| `execKey`, `execKeyInt`, `itemHotkeyMode` | Hotkey handling. |
| `soundLoop`, `cinematic` | Looping sound or video. |
| `ownerdraw`, `ownerdrawFlag` | Drawing handled by C code. |

## 6. itemDef settings

### Identity and layout

| Setting | Meaning |
|---|---|
| `name "x"` | Item name, used by scripts. |
| `group "x"` | Lets a script act on several items at once. |
| `rect x y w h` | Position inside the menu. |
| `origin x y` | Extra offset added to the position. |
| `type ITEM_TYPE_*` | Kind of control (section 7). |
| `visible 0/1` | Shown or hidden at start. |
| `decoration` | Not clickable and takes no focus. |
| `notselectable`, `noToggle` | Restrict selection or toggling. |

### Look

| Setting | Meaning |
|---|---|
| `style`, `border`, `bordersize` | Window style and border. |
| `backcolor`, `forecolor`, `bordercolor`, `outlinecolor` | Colours. |
| `background "shader"` | Image. |
| `addColorRange`, `addColorRangeRel` | Colour changes by value range. |

### Text

| Setting | Meaning |
|---|---|
| `text "..."`, `textfile` | The text, or a file to read it from. |
| `textfont UI_FONT_*` | `ARIBLK_16`, `ARIBLK_27`, `COURBD_21` or `COURBD_30`. |
| `textscale .2` | Text size of this item. The player's Text Size setting multiplies it (section 12). |
| `textalign` | `ITEM_ALIGN_LEFT`, `CENTER`, `RIGHT` or `CENTER2`. |
| `textalignx`, `textaligny` | Text offset inside the rect. |
| `textstyle` | `ITEM_TEXTSTYLE_NORMAL`, `BLINK`, `PULSE`, `SHADOWED`, `OUTLINED`, `OUTLINESHADOWED`, `SHADOWEDMORE`. |
| `autowrapped`, `wrapped` | Line wrapping. |
| `textasint`, `textasfloat` | Show a cvar value as a number. |
| `tooltip "..."` | Hover help. Position with `tooltipalignx` and `tooltipaligny`. |

### Values

| Setting | Meaning |
|---|---|
| `cvar "name"` | Game variable the control reads and writes. |
| `cvarFloat "name" default min max` | For sliders. |
| `cvarFloatList { "Label" 1 "Other" 2 }` | Choices with numeric values. |
| `cvarStrList { "Label"; "value" }` | Choices with text values. |
| `cvarListUndefined "text"` | Shown when the value matches no choice. |
| `maxChars`, `maxPaintChars` | Typing limit and visible width of edit fields. |

A list can hold at most 32 choices.

### Events

`action`, `accept`, `onFocus`, `leaveFocus`, `mouseEnter`, `mouseExit`, `mouseEnterText`, `mouseExitText`, `doubleclick`, `onEnter`, `onEsc`, `contextmenu` and `execKey "k" { }`. Sound on focus is set with `focusSound`.

### Conditions

| Setting | Meaning |
|---|---|
| `cvarTest "name"` | The cvar that the next four settings check. |
| `showCvar { "a" ; "b" }` | Visible only if the value is in the list. |
| `hideCvar { "a" }` | Hidden if the value is in the list. |
| `enableCvar { "a" }` | Usable only if the value is in the list. |
| `disableCvar { "a" }` | Disabled if the value is in the list. |
| `settingEnabled`, `settingDisabled` | Show based on a server setting. |
| `voteFlag` | Show based on which votes the server allows. |

Example:

```c
cvarTest "ui_netGameType"
hideCvar { 5 }
```

### Lists, models and special items

- List boxes: `feeder` (which data, `FEEDER_*`), `elementwidth`, `elementheight`, `elementtype`, `columns`, `horizontalscroll`.
- Models: `asset_model`, `model_origin`, `model_fovx`, `model_fovy`, `model_angle`, `model_rotation`, `model_animplay`.
- Other: `asset_shader`, `cinematic`, `ownerdraw`, `ownerdrawFlag`, `align`, `special`.

## 7. Item types

| Type | Control |
|---|---|
| `ITEM_TYPE_TEXT` | Plain text. |
| `ITEM_TYPE_BUTTON` | Button. |
| `ITEM_TYPE_RADIOBUTTON` | Radio button. |
| `ITEM_TYPE_CHECKBOX` | Check box. |
| `ITEM_TYPE_TRICHECKBOX` | Three-state check box. |
| `ITEM_TYPE_YESNO` | Yes/No switch. |
| `ITEM_TYPE_MULTI` | Cycles through a list of choices. |
| `ITEM_TYPE_SLIDER` | Slider. |
| `ITEM_TYPE_EDITFIELD` | Text input. |
| `ITEM_TYPE_NUMERICFIELD` | Number input. |
| `ITEM_TYPE_BIND` | Key binding. |
| `ITEM_TYPE_LISTBOX` | Scrolling list. |
| `ITEM_TYPE_COMBO` | Drop-down list. |
| `ITEM_TYPE_MODEL`, `ITEM_TYPE_MENUMODEL` | 3D model. |
| `ITEM_TYPE_OWNERDRAW` | Drawn by C code. |
| `ITEM_TYPE_TIMEOUT_COUNTER` | Countdown. |

## 8. Macros

Macros build one or more `itemDef`s for you. The arguments `x, y, w, h` come first unless a name is listed before them.

| Macro | Arguments after `x, y, w, h` |
|---|---|
| `WINDOW` | Takes only `( title, gradientStart )`. |
| `SUBWINDOW`, `SUBWINDOWBLACK` | `title` |
| `BUTTON` | `text, scale, textY, action` |
| `BUTTONEXT` | `text, scale, textY, action, extra` |
| `LABEL`, `LABELWHITE` | `text, scale, align, alignX, alignY` |
| `CVARLABEL`, `CVARFLOATLABEL` | `cvar, scale, align, alignX, alignY` |
| `YESNO`, `CHECKBOX`, `BIND` | `text, scale, textY, cvar, tooltip` |
| `YESNOACTION`, `CHECKBOXACTION`, `TRICHECKBOXACTION` | `text, scale, textY, cvar, action, tooltip` |
| `MULTI`, `MULTILEFT` | `text, scale, textY, cvar, list, tooltip` |
| `MULTIACTION`, `MULTIACTIONLEFT` | `text, scale, textY, cvar, list, action, tooltip` |
| `SLIDER` | `text, scale, textY, "cvar" default min max, tooltip` |
| `EDITFIELD`, `EDITFIELDLEFT` | `text, scale, textY, cvar, maxChars, maxPaintChars, tooltip` |
| `NUMERICFIELD` | `text, scale, textY, cvar, maxChars, tooltip` |

There are also `NAMEDBUTTON`, `NAMEDBUTTONEXT`, `CHECKBOXNOTEXT`, `CHECKBOXNOTEXTACTION`, `CHECKBOXALIGNX`, `CHECKBOXALIGNXACTION`, `YESNOALIGNX`, `TRICHECKBOXACTIONMULTI` and `NUMERICFIELDLEFTEXT`. See `menumacros.h` for their arguments.

Things to watch:

- Arguments are split at commas. Separate several commands in an action with `;`, never with a comma.
- Macros name items after their text, for example `"bttn" + "BACK"`. Two controls with the same text share a name, so a script aimed at one affects both.
- `WINDOW` uses the front-end look when `FUI` is defined and the in-game look otherwise.
- `$evalint(...)` and `$evalfloat(...)` calculate a value while the file loads.

## 9. Styles and borders

| Style | Effect |
|---|---|
| `WINDOW_STYLE_EMPTY` | No background. |
| `WINDOW_STYLE_FILLED` | Filled with `backcolor`. |
| `WINDOW_STYLE_GRADIENT` | Gradient bar. |
| `WINDOW_STYLE_SHADER` | Image or shader. |
| `WINDOW_STYLE_TEAMCOLOR` | Team colour. |
| `WINDOW_STYLE_CINEMATIC` | Video. |

Borders: `WINDOW_BORDER_NONE`, `FULL`, `HORZ`, `VERT`, `KCGRADIENT`.

## 10. Script commands

Use these inside `action`, `onOpen`, `onESC` and other events. Separate them with `;`.

| Command | Use |
|---|---|
| `open menu`, `close menu` | Open or close a menu. |
| `closeall`, `closeallothermenus` | Close several menus. |
| `show item`, `hide item` | Show or hide items. |
| `fadein item`, `fadeout item` | Fade items. |
| `fadeinmenu menu`, `fadeoutmenu menu` | Fade a menu. |
| `setcvar name value` | Set a cvar. |
| `copycvar from to` | Copy one cvar to another. |
| `clearcvar name` | Empty a cvar. |
| `exec "command"`, `execnow` | Run a console command. |
| `play "sound"`, `playlooped` | Play a sound. |
| `setcolor colortype r g b a` | Colour the current item. |
| `setitemcolor item colortype r g b a` | Colour items by name or group. |
| `setmenuitemcolor menu item colortype r g b a` | Same, in another menu. |
| `setbackground "shader"` | Change the current item's image. |
| `setfocus item`, `clearfocus`, `setmenufocus`, `setEditFocus` | Move focus. |
| `conditionalopen cvar test menuTrue menuFalse` | Open one of two menus. |
| `conditionalscript cvar test ( "a" ) ( "b" )` | Run one of two scripts. |
| `uiScript name` | Call a C function in the UI module. |
| `abort` | Stop the script. |

For `conditionalopen`, test `0` means "cvar is not zero" and test `1` means "cvar is not empty". `conditionalscript` also accepts `2` for special checks written in C, and `3` to compare with a number placed after the two scripts.

The parser also knows `transition`, `orbit`, `showpage`, `setteamcolor`, `setplayermodel`, `setplayerhead`, `addlistitem`, `clipboard`, `setasset`, `execwolfconfig`, `checkautoupdate` and `getautoupdate`.

### Common uiScript names

| Name | Use |
|---|---|
| `systemCvarsGet`, `systemCvarsApply`, `systemCvarsReset` | Load, apply or discard system settings. |
| `vidSave`, `vidReset`, `vidConfirm` | Keep or restore video settings. |
| `glCustom` | Mark the video quality preset as custom. |
| `saveControls`, `loadControls`, `defaultControls` | Key bindings. |
| `RefreshServers`, `JoinServer` | Server browser. |
| `StartServer` | Host a game. |
| `closeingame`, `Leave`, `Quit` | Leave menus, server or game. |

New names need C code in `UI_RunMenuScript` (`ui_main.c`) and a rebuilt UI module.

## 11. Changing the resolution list

The "Resolution:" line appears in `options_system.menu`, `profile_create.menu` and `profile_create_initial.menu`. Keep all three the same.

Values 3 to 11 are the engine's `r_mode` numbers. Values 100 and up are custom sizes added by the widescreen work. Each must also be in the `customModes` table in `ui_shared.c`:

```c
{ 104, 2560, 1080 },
```

```c
"2560*1080" 104
```

Rebuild the `ui` and `cgame` modules after changing the table.

## 12. Display and text size settings

The widescreen patch adds a **Display** section to Options → System (`options_system.menu`).

| Menu entry | Cvar | Values | Default |
|---|---|---|---|
| Widescreen Fix | `cg_fixedAspect` | 0 or 1 | 1 |
| Field of View | `cg_fov` | 90 to 120 on the slider, measured at 4:3 | 90 |
| Text Size | `ui_textScale` | 0.85, 1, 1.15, 1.3 | 1 |

Changes apply immediately, and **Back** does not undo them.

```c
SUBWINDOW( 6, 350, (SUBWINDOW_WIDTH), 52, "DISPLAY" )
YESNO( 8, 366, (SUBWINDOW_WIDTH)-4, 10, "Widescreen Fix:", .2, 8, "cg_fixedAspect", "Keep correct proportions on wide screens" )
SLIDER( 8, 378, (SUBWINDOW_WIDTH)-4, 10, "Field of View:", .2, 8, "cg_fov" 90 90 120, "Horizontal field of view, measured at 4:3" )
CVARFLOATLABEL( 8, 378, (SUBWINDOW_WIDTH)-4, 10, "cg_fov", .2, ITEM_ALIGN_RIGHT, $evalfloat((SUBWINDOW_WIDTH)-4), 8 )
MULTI( 8, 390, (SUBWINDOW_WIDTH)-4, 10, "Text Size:", .2, 8, "ui_textScale", cvarFloatList { "Small" .85 "Normal" 1 "Large" 1.15 "Extra Large" 1.3 }, "Size of the text in menus" )
```

### How text size works

- `UI_GlyphScale` in `ui_main.c` applies the setting to both drawing and measuring text, and limits it to 0.8–1.3.
- It affects menus, including those opened during a match. It does not affect the HUD.
- Rects do not grow with the text. Check long labels at Extra Large.
- `Menus_ResetTextExtents` in `ui_shared.c` clears cached text sizes when the value changes, so alignment stays correct.

To offer other sizes, edit the `cvarFloatList`. For values outside 0.8–1.3, also change the limits in `UI_GlyphScale` and rebuild the UI module.

### Adding your own setting

1. Add the control to a menu. Make room by moving lower items down and increasing `WINDOW_HEIGHT`, keeping the window within the 480-high screen.
2. Register the cvar in `cvarTable` in `ui_main.c` with a default, so the control shows a value on first run.
3. Read the cvar in the code that should react to it.
4. Rebuild the module and package the menu.

## 13. Troubleshooting

| Problem | Check |
|---|---|
| Menu does not appear | Is it in `menus.txt`? Does the `name` match the `open` command? |
| Change has no effect | Is the file inside the pk3, and does that pk3 sort last? Is the server pure? |
| Parse error | Look for a missing `}` or quote, or a stray comma in a macro argument. |
| Text is cut off or misplaced | Check the player's Text Size setting, then adjust the rect, `textscale`, `textalignx` and `textaligny`. |
| Button does nothing | Remove `decoration`, check `visible 1`, and check for an overlapping item. |
| Setting is not saved | Check the cvar name. Settings named `ui_*` often need an apply step. |
