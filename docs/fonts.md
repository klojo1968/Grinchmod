# Fonts and HUD text size

| cvar | default | effect |
|---|---|---|
| `ui_fontSet` | empty | Loads `fonts/<set>_ariblk_*` and `<set>_courbd_*` instead of the stock files. 1 to 8 letters or digits. |
| `cg_hudTextScale` | 1 | Size of in-game HUD text, 0.75 to 1.5. |

At a screen height of 1000 or more, files with twice the point size
(32, 54, 42, 60) are used when present. Build them with `Tools/make_fonts.py`.

The renderer holds 10 fonts until it restarts, so switching sets a second time
in one session triggers `vid_restart`. On pure servers the server needs the
font pk3 too.

`cg_hudTextScale` covers chat, health, XP, ammo, popups, the round timer, FPS,
the demo recording line, centre messages and crosshair names.

`cg_ttfText` (default 1) draws scoreboard and overlay text with the menu
fixed-width font. Set it to 0 for the old bitmap characters.

`cg_overlayTextScale` (default 1, range 0.7 to 1.3) sizes that text. It needs
`cg_ttfText 1`. Above 1.1 letters only grow taller.

`cg_messageTextScale` (default 1, range 0.5 to 1.5) sizes the Limbo menu, follow,
spectator, wounded, warmup and vote messages.
