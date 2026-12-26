# Grinchmod menubestanden: hoe ze te wijzigen

Deze handleiding behandelt de `.menu`-bestanden in `GameInterfaces/ET/etmain/ui`. Deze is gebaseerd op de menu-parser (`src/ui/ui_shared.c`) en de macro's (`etmain/ui/menumacros.h`) in deze mod.

## 1. De bestanden

| Bestand | Doel |
|---|---|
| `menus.txt` | Lijst met alle menu's die worden geladen. Een menu dat ontbreekt in deze lijst bestaat niet in het spel. |
| `global.menu` | Gedeelde assets: lettertypes, cursor, geluiden, fade-instellingen. |
| `menudef.h` | Benoemde constanten zoals `ITEM_TYPE_BUTTON`. |
| `menumacros.h` | Kant-en-klare besturingselementen zoals `BUTTON` en `YESNO`. |
| `main.menu`, `options_*.menu`, ... | Front-end menu's. |
| `ingame_*.menu` | Menu's die tijdens een wedstrijd worden geopend. |
| `wm_*.menu` | Quick chat- en fireteam chat-menu's. |

Een groot deel van de in-game HUD wordt getekend door C-code in `src/cgame`, niet door menubestanden. Om health, munitie of het kompas te verplaatsen, bewerk je `cg_draw.c`.

## 2. Werkwijze

1. Bewerk het `.menu`-bestand in een platte teksteditor.
2. Verpak de gewijzigde bestanden in een `.pk3` (een zip-bestand) en behoud daarbij de `ui/`-map erin.
3. Plaats de pk3 in je mod-map.
4. Start het spel, of typ `/ui_load` in de console om de front-end menu's opnieuw te laden.
5. Lees de console voor parseerfouten (parse errors). Elke fout noemt meestal het bestand en het regelnummer.

Tips:

- Een pure server (`sv_pure 1`) accepteert alleen bestanden uit overeenkomende pk3's. Draai voor het testen je eigen server met `sv_pure 0`.
- Wanneer twee pk3's hetzelfde bestand bevatten, wint degene die alfabetisch het laatst wordt gesorteerd.
- `etmain/make-pak2.sh` verpakt alleen de bestanden die het bij naam noemt. De breedbeeld-patch voegt `options_system.menu`, `profile_create.menu` en `profile_create_initial.menu` toe. Voeg elk ander menu dat je wijzigt toe, anders komt je wijziging niet in `pak2.pk3`.

## 3. Schermcoördinaten

Menu's worden ingedeeld op een virtueel scherm van **640 breed en 480 hoog**. `0 0` is linksboven.

```
rect  x  y  width  height
```

Een `menuDef` rect is een positie op het scherm. Een `itemDef` rect is **relatief ten opzichte van het menu**. Een item op `6 32` in een menu op `16 16` verschijnt op `22 48`.

Met de breedbeeld-patch wordt de 640×480-indeling gecentreerd op breedbeeldschermen. Alles waarvan de uiteindelijke positie de volledige breedte beslaat (linkerrand op 0 of minder, rechterrand op 640 of meer) wordt uitgerekt om het scherm te vullen.

## 4. Structuur van een menu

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

Om het aan het spel toe te voegen:

1. Sla het op als `ui/my_menu.menu`.
2. Voeg `loadMenu { "ui/my_menu.menu" }` toe aan `menus.txt`.
3. Voeg een knop toe in een bestaand menu met de actie `close options ; open my_menu`.

Definieer `WINDOW_X`, `WINDOW_Y`, `WINDOW_WIDTH`, `WINDOW_HEIGHT` en `GROUP_NAME` **voordat** je `menumacros.h` include.

## 5. menuDef-instellingen

| Instelling | Betekenis |
|---|---|
| `name "x"` | Naam die wordt gebruikt door `open` en `close`. |
| `rect x y w h` | Positie en grootte. |
| `visible 0/1` | Of het wordt weergegeven zonder te worden geopend. |
| `fullscreen 0/1` | Of het menu het hele scherm bedekt. |
| `style`, `border`, `borderSize` | Achtergrond- en randtype (sectie 9). |
| `backcolor`, `forecolor`, `bordercolor`, `outlinecolor` | Kleuren als `r g b a`, elk van 0 tot 1. |
| `focuscolor`, `disablecolor` | Kleuren voor gefocuste en uitgeschakelde items. |
| `background "shader"` | Achtergrondafbeelding. |
| `onOpen { }`, `onClose { }` | Scripts die worden uitgevoerd bij openen en sluiten. |
| `onESC { }`, `onEnter { }` | Scripts voor de Escape- en Enter-toetsen. |
| `onTimeout { }` | Script dat wordt uitgevoerd wanneer de tijd van het menu verstrijkt. |
| `fadeClamp`, `fadeCycle`, `fadeAmount` | Fade-sterkte, interval en stapgrootte. |
| `popup`, `modal`, `alwaysontop` | Hoe het menu stapelt en invoer aanneemt. |
| `outOfBoundsClick` | Handelt klikken buiten het menu af. |
| `execKey`, `execKeyInt`, `itemHotkeyMode` | Sneltoetsafhandeling. |
| `soundLoop`, `cinematic` | Herhalend geluid of video. |
| `ownerdraw`, `ownerdrawFlag` | Tekenen afgehandeld door C-code. |

## 6. itemDef-instellingen

### Identiteit en indeling

| Instelling | Betekenis |
|---|---|
| `name "x"` | Itemnaam, gebruikt door scripts. |
| `group "x"` | Laat een script op meerdere items tegelijk werken. |
| `rect x y w h` | Positie binnen het menu. |
| `origin x y` | Extra verschuiving (offset) toegevoegd aan de positie. |
| `type ITEM_TYPE_*` | Soort besturingselement (sectie 7). |
| `visible 0/1` | Zichtbaar of verborgen bij de start. |
| `decoration` | Niet klikbaar en krijgt geen focus. |
| `notselectable`, `noToggle` | Beperk selectie of schakelen (toggling). |

### Uiterlijk

| Instelling | Betekenis |
|---|---|
| `style`, `border`, `bordersize` | Vensterstijl en rand. |
| `backcolor`, `forecolor`, `bordercolor`, `outlinecolor` | Kleuren. |
| `background "shader"` | Afbeelding. |
| `addColorRange`, `addColorRangeRel` | Kleurveranderingen op basis van waardebereik. |

### Tekst

| Instelling | Betekenis |
|---|---|
| `text "..."`, `textfile` | De tekst, of een bestand om deze uit te lezen. |
| `textfont UI_FONT_*` | `ARIBLK_16`, `ARIBLK_27`, `COURBD_21` of `COURBD_30`. |
| `textscale .2` | Tekstgrootte van dit item. De instelling Tekstgrootte (Text Size) van de speler vermenigvuldigt dit (sectie 12). |
| `textalign` | `ITEM_ALIGN_LEFT`, `CENTER`, `RIGHT` of `CENTER2`. |
| `textalignx`, `textaligny` | Tekstverschuiving binnen de rect. |
| `textstyle` | `ITEM_TEXTSTYLE_NORMAL`, `BLINK`, `PULSE`, `SHADOWED`, `OUTLINED`, `OUTLINESHADOWED`, `SHADOWEDMORE`. |
| `autowrapped`, `wrapped` | Regelterugloop (line wrapping). |
| `textasint`, `textasfloat` | Toon een cvar-waarde als een getal. |
| `tooltip "..."` | Zwevende helptekst (hover help). Positioneer met `tooltipalignx` en `tooltipaligny`. |

### Waarden

| Instelling | Betekenis |
|---|---|
| `cvar "name"` | Spelvariabele die het besturingselement leest en schrijft. |
| `cvarFloat "name" default min max` | Voor schuifregelaars (sliders). |
| `cvarFloatList { "Label" 1 "Other" 2 }` | Keuzes met numerieke waarden. |
| `cvarStrList { "Label"; "value" }` | Keuzes met tekstwaarden. |
| `cvarListUndefined "text"` | Wordt getoond wanneer de waarde met geen enkele keuze overeenkomt. |
| `maxChars`, `maxPaintChars` | Typelimiet en zichtbare breedte van invoervelden. |

Een lijst kan maximaal 32 keuzes bevatten.

### Gebeurtenissen (Events)

`action`, `accept`, `onFocus`, `leaveFocus`, `mouseEnter`, `mouseExit`, `mouseEnterText`, `mouseExitText`, `doubleclick`, `onEnter`, `onEsc`, `contextmenu` en `execKey "k" { }`. Geluid bij focus wordt ingesteld met `focusSound`.

### Voorwaarden

| Instelling | Betekenis |
|---|---|
| `cvarTest "name"` | De cvar die de volgende vier instellingen controleren. |
| `showCvar { "a" ; "b" }` | Alleen zichtbaar als de waarde in de lijst staat. |
| `hideCvar { "a" }` | Verborgen als de waarde in de lijst staat. |
| `enableCvar { "a" }` | Alleen bruikbaar als de waarde in de lijst staat. |
| `disableCvar { "a" }` | Uitgeschakeld als de waarde in de lijst staat. |
| `settingEnabled`, `settingDisabled` | Toon op basis van een serverinstelling. |
| `voteFlag` | Toon op basis van welke stemmen (votes) de server toestaat. |

Voorbeeld:

```c
cvarTest "ui_netGameType"
hideCvar { 5 }
```

### Lijsten, modellen en speciale items

- Keuzelijsten (list boxes): `feeder` (welke data, `FEEDER_*`), `elementwidth`, `elementheight`, `elementtype`, `columns`, `horizontalscroll`.
- Modellen: `asset_model`, `model_origin`, `model_fovx`, `model_fovy`, `model_angle`, `model_rotation`, `model_animplay`.
- Overige: `asset_shader`, `cinematic`, `ownerdraw`, `ownerdrawFlag`, `align`, `special`.

## 7. Itemtypes

| Type | Besturingselement |
|---|---|
| `ITEM_TYPE_TEXT` | Platte tekst. |
| `ITEM_TYPE_BUTTON` | Knop. |
| `ITEM_TYPE_RADIOBUTTON` | Keuzerondje (radio button). |
| `ITEM_TYPE_CHECKBOX` | Selectievakje (checkbox). |
| `ITEM_TYPE_TRICHECKBOX` | Selectievakje met drie statussen. |
| `ITEM_TYPE_YESNO` | Ja/Nee-schakelaar. |
| `ITEM_TYPE_MULTI` | Doorloopt een lijst met keuzes. |
| `ITEM_TYPE_SLIDER` | Schuifregelaar (slider). |
| `ITEM_TYPE_EDITFIELD` | Tekstinvoer. |
| `ITEM_TYPE_NUMERICFIELD` | Getalinvoer. |
| `ITEM_TYPE_BIND` | Toetsbinding (key binding). |
| `ITEM_TYPE_LISTBOX` | Scrollbare lijst. |
| `ITEM_TYPE_COMBO` | Vervolgkeuzelijst (drop-down). |
| `ITEM_TYPE_MODEL`, `ITEM_TYPE_MENUMODEL` | 3D-model. |
| `ITEM_TYPE_OWNERDRAW` | Getekend door C-code. |
| `ITEM_TYPE_TIMEOUT_COUNTER` | Afteltimer (countdown). |

## 8. Macro's

Macro's bouwen een of meer `itemDef`s voor je. De argumenten `x, y, w, h` komen als eerste, tenzij er een naam voor staat.

| Macro | Argumenten na `x, y, w, h` |
|---|---|
| `WINDOW` | Neemt alleen `( title, gradientStart )`. |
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

Er zijn ook `NAMEDBUTTON`, `NAMEDBUTTONEXT`, `CHECKBOXNOTEXT`, `CHECKBOXNOTEXTACTION`, `CHECKBOXALIGNX`, `CHECKBOXALIGNXACTION`, `YESNOALIGNX`, `TRICHECKBOXACTIONMULTI` en `NUMERICFIELDLEFTEXT`. Zie `menumacros.h` voor hun argumenten.

Aandachtspunten:

- Argumenten worden gesplitst op komma's. Scheid meerdere opdrachten in een actie met `;`, nooit met een komma.
- Macro's noemen items naar hun tekst, bijvoorbeeld `"bttn" + "BACK"`. Twee besturingselementen met dezelfde tekst delen een naam, zodat een script gericht op de een ze allebei beïnvloedt.
- `WINDOW` gebruikt het front-end uiterlijk wanneer `FUI` is gedefinieerd en anders het in-game uiterlijk.
- `$evalint(...)` en `$evalfloat(...)` berekenen een waarde terwijl het bestand wordt geladen.

## 9. Stijlen en randen

| Stijl | Effect |
|---|---|
| `WINDOW_STYLE_EMPTY` | Geen achtergrond. |
| `WINDOW_STYLE_FILLED` | Gevuld met `backcolor`. |
| `WINDOW_STYLE_GRADIENT` | Verloopbalk (gradient). |
| `WINDOW_STYLE_SHADER` | Afbeelding of shader. |
| `WINDOW_STYLE_TEAMCOLOR` | Teamkleur. |
| `WINDOW_STYLE_CINEMATIC` | Video. |

Randen: `WINDOW_BORDER_NONE`, `FULL`, `HORZ`, `VERT`, `KCGRADIENT`.

## 10. Scriptopdrachten

Gebruik deze binnen `action`, `onOpen`, `onESC` en andere gebeurtenissen. Scheid ze met `;`.

| Opdracht | Gebruik |
|---|---|
| `open menu`, `close menu` | Open of sluit een menu. |
| `closeall`, `closeallothermenus` | Sluit meerdere menu's. |
| `show item`, `hide item` | Toon of verberg items. |
| `fadein item`, `fadeout item` | Fade items in of uit. |
| `fadeinmenu menu`, `fadeoutmenu menu` | Fade een menu in of uit. |
| `setcvar name value` | Stel een cvar in. |
| `copycvar from to` | Kopieer de ene cvar naar de andere. |
| `clearcvar name` | Maak een cvar leeg. |
| `exec "command"`, `execnow` | Voer een console-opdracht uit. |
| `play "sound"`, `playlooped` | Speel een geluid af. |
| `setcolor colortype r g b a` | Kleur het huidige item. |
| `setitemcolor item colortype r g b a` | Kleur items op naam of groep. |
| `setmenuitemcolor menu item colortype r g b a` | Zelfde, in een ander menu. |
| `setbackground "shader"` | Wijzig de afbeelding van het huidige item. |
| `setfocus item`, `clearfocus`, `setmenufocus`, `setEditFocus` | Verplaats focus. |
| `conditionalopen cvar test menuTrue menuFalse` | Open een van twee menu's. |
| `conditionalscript cvar test ( "a" ) ( "b" )` | Voer een van twee scripts uit. |
| `uiScript name` | Roep een C-functie aan in de UI-module. |
| `abort` | Stop het script. |

Voor `conditionalopen` betekent test `0` "cvar is niet nul" en test `1` "cvar is niet leeg". `conditionalscript` accepteert ook `2` voor speciale controles geschreven in C, en `3` om te vergelijken met een getal dat na de twee scripts is geplaatst.

De parser kent ook `transition`, `orbit`, `showpage`, `setteamcolor`, `setplayermodel`, `setplayerhead`, `addlistitem`, `clipboard`, `setasset`, `execwolfconfig`, `checkautoupdate` en `getautoupdate`.

### Veelgebruikte uiScript-namen

| Naam | Gebruik |
|---|---|
| `systemCvarsGet`, `systemCvarsApply`, `systemCvarsReset` | Laad, pas toe of negeer systeeminstellingen. |
| `vidSave`, `vidReset`, `vidConfirm` | Behoud of herstel video-instellingen. |
| `glCustom` | Markeer de videokwaliteit-preset als aangepast (custom). |
| `saveControls`, `loadControls`, `defaultControls` | Toetsbindingen. |
| `RefreshServers`, `JoinServer` | Serverbrowser. |
| `StartServer` | Host een spel. |
| `closeingame`, `Leave`, `Quit` | Verlaat menu's, server of spel. |

Nieuwe namen vereisen C-code in `UI_RunMenuScript` (`ui_main.c`) en een opnieuw gecompileerde UI-module.

## 11. De resolutielijst wijzigen

De regel "Resolution:" verschijnt in `options_system.menu`, `profile_create.menu` en `profile_create_initial.menu`. Houd ze alle drie gelijk.

Waarden 3 tot en met 11 zijn de `r_mode`-nummers van de engine. Waarden 100 en hoger zijn aangepaste formaten die door het breedbeeldwerk zijn toegevoegd. Elke waarde moet ook in de `customModes`-tabel in `ui_shared.c` staan:

```c
{ 104, 2560, 1080 },
```

```c
"2560*1080" 104
```

Compileer de modules `ui` en `cgame` opnieuw na het wijzigen van de tabel.

## 12. Beeldscherm- en tekstgrootte-instellingen

De breedbeeld-patch voegt een sectie **Display** toe aan Options → System (`options_system.menu`).

| Menu-item | Cvar | Waarden | Standaard |
|---|---|---|---|
| Widescreen Fix | `cg_fixedAspect` | 0 of 1 | 1 |
| Field of View | `cg_fov` | 90 tot 120 op de schuifregelaar, gemeten op 4:3 | 90 |
| Text Size | `ui_textScale` | 0.85, 1, 1.15, 1.3 | 1 |

Wijzigingen worden direct toegepast en **Back** maakt ze niet ongedaan.

```c
SUBWINDOW( 6, 350, (SUBWINDOW_WIDTH), 52, "DISPLAY" )
YESNO( 8, 366, (SUBWINDOW_WIDTH)-4, 10, "Widescreen Fix:", .2, 8, "cg_fixedAspect", "Keep correct proportions on wide screens" )
SLIDER( 8, 378, (SUBWINDOW_WIDTH)-4, 10, "Field of View:", .2, 8, "cg_fov" 90 90 120, "Horizontal field of view, measured at 4:3" )
CVARFLOATLABEL( 8, 378, (SUBWINDOW_WIDTH)-4, 10, "cg_fov", .2, ITEM_ALIGN_RIGHT, $evalfloat((SUBWINDOW_WIDTH)-4), 8 )
MULTI( 8, 390, (SUBWINDOW_WIDTH)-4, 10, "Text Size:", .2, 8, "ui_textScale", cvarFloatList { "Small" .85 "Normal" 1 "Large" 1.15 "Extra Large" 1.3 }, "Size of the text in menus" )
```

### Hoe tekstgrootte werkt

- `UI_GlyphScale` in `ui_main.c` past de instelling toe op zowel het tekenen als het meten van tekst, en beperkt deze tot 0.8–1.3.
- Het heeft invloed op menu's, inclusief menu's die tijdens een wedstrijd worden geopend. Het heeft geen invloed op de HUD.
- Rects groeien niet mee met de tekst. Controleer lange labels op Extra Large.
- `Menus_ResetTextExtents` in `ui_shared.c` wist gecachete tekstgroottes wanneer de waarde verandert, zodat de uitlijning correct blijft.

Om andere formaten aan te bieden, bewerk je de `cvarFloatList`. Voor waarden buiten 0.8–1.3 moet je ook de limieten in `UI_GlyphScale` wijzigen en de UI-module opnieuw compileren.

### Je eigen instelling toevoegen

1. Voeg het besturingselement toe aan een menu. Maak ruimte door lagere items naar beneden te verplaatsen en `WINDOW_HEIGHT` te vergroten, terwijl je het venster binnen het 480 hoge scherm houdt.
2. Registreer de cvar in `cvarTable` in `ui_main.c` met een standaardwaarde, zodat het besturingselement bij de eerste keer opstarten een waarde toont.
3. Lees de cvar in de code die erop moet reageren.
4. Compileer de module opnieuw en verpak het menu.

## 13. Problemen oplossen

| Probleem | Controleer |
|---|---|
| Menu verschijnt niet | Staat het in `menus.txt`? Komt de `name` overeen met de `open`-opdracht? |
| Wijziging heeft geen effect | Zit het bestand in de pk3 en wordt die pk3 als laatste gesorteerd? Is de server pure? |
| Parseerfout (parse error) | Zoek naar een ontbrekende `}` of aanhalingsteken, of een verdwaalde komma in een macro-argument. |
| Tekst is afgesneden of staat verkeerd | Controleer de instelling Tekstgrootte (Text Size) van de speler en pas vervolgens de rect, `textscale`, `textalignx` en `textaligny` aan. |
| Knop doet niets | Verwijder `decoration`, controleer `visible 1` en controleer op een overlappend item. |
| Instelling wordt niet opgeslagen | Controleer de cvar-naam. Instellingen met de naam `ui_*` hebben vaak een toepas-stap (apply step) nodig. |