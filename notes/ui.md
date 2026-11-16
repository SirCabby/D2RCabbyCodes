# The automap and Show Items kept between games; the health bars

What the UI thread does for them: the automap's and the two Show Items keys' states kept between games, the
cinematics that close the automap, the monster health bars and the boss bar.

## Kept between games

Kept between games: on the UI thread (the pump) while a game runs, the automap's UI var and the two Show
Items bytes are read (a Show Items key only while its display mode is Toggle; the modes read with them, 250 ms apart
at the least, while one of its options is on) and what they are is remembered (the TOML's automap_was_open /
show_items_was_on / show_items_unfiltered_was_on, written by the watchdog once a change has held 1.5 s, or at
GameLeft). They are read when something says they may have changed (remember::look: a UI message of the game's that
is an input other than the pointer moving, or PanelManager's; a switch or number changed in the panel or the
console): in the frame after it and once more 150 ms later, and once a second besides. Nothing is recorded
under the Esc menu or once the game is being left (PausePanelMessage ExitGame, FrontEndNavigation ToFrontEnd). At a
game's load (GameJoined / LocalPlayerReady, once per session generation), once the client player stands in the game
(alive, a level known), a key whose state differs from the remembered one is pressed through the key-action table
(ids 7, 37, 67, each entry checked at bind: the game's handler or thunk, or a loader jump out of the image; the Show
Items entries pinned by their release thunks), at most 6 presses 250 ms apart, and kept so until the loading screen is
gone (PanelManager Close/UnloadPanel LoadScreenPanel; 10 s without it) and at least 1 s has passed (every frame,
for those seconds); then tracking
starts. Pressing through the table matters: D2RCore's wrappers update its session memory, so its own restore agrees;
opening the panel directly (0xCD7C0) would leave its memory stale and it would close the map again.

## Cinematics close the automap

Cinematics close the automap (reported 2026-10-03: "when changing acts it seems the map gets closed even if it's set
to stay open"; the game log of that day has Andariel killed at 14:21:27 and Lut Gholein at 14:22:04, so act02start
played). Every panel the game opens goes through the panel gate (the record: panel gate), and the automap's row of its
rules closes the automap only for panel 17, the cinematics', which the video helper opens as a progression video plays
(the first arrival in Acts 2, 3 and 4 after the act's boss, Diablo's end with the expansion's intro, Baal's end) and
closes at MovieComplete; nothing in the game opens the map again. A waypoint between acts plays none, and the map stays
open (the trace of 2026-09-29: no PanelManager message of the AutoMap's from the LoadScreenPanel's opening to past its
unloading). The other ways the game closes the map itself are the close-all routine's automap flag (leaving a game,
the Esc key with nothing else open, and packet 0x62 with type 6, which only a debug command and a classic game's quest
timer send). So: sites.cpp derives the gate's rules from the Automap key's toggle (its gate call, the gate's walk over
the UI vars and its rules, 32 panels) and game.cpp reads the automap's row at bind ("game: key actions: ... the game
closes the automap as panel 17 opens"). While one of those panels is open (game::automap_held_closed), the tracker
records nothing ("remember: a cinematic of the game's closed the automap - it is opened again once the cinematic is
over", when the map was remembered open); once it is closed (a look at "Cinematics" messages, else the look once a
second), the three are put back as at a load (the same presses and checks), after a loading screen still up (an act
change's; LoadScreenPanel OpenPanel to Close/UnloadPanel, 10 s at the most) and kept 1 s ("remember: the automap is
open again after the game's cinematic (1 press)"); a dead or absent character is waited for without the load's 60 s
limit. Without the gate's rules everything is recorded as before. No new hook and no new routine called: the rules are
static data (base-relocated), and the presses are the load's.

## Health bars

Health bars: once a frame on the UI thread, walk the client's monster table, drop the dead, the ones that cannot be
attacked (unit flag 0x4: hydras and the like, which the other tests let through), MonStats NPCs and unkillables and
whatever CLIENT_IsHostile rejects, read stat 6, and ask UnitAboveHeadToScreen for the anchor; the
present thread scales render pixels to the window and draws (hidden under the open side's half, and while the pause
menu is up). The one piece that works at every frame (the bars follow what moves), and only with something to
follow: with both switches off, outside a game, in a town or under the Esc menu the walk is not made and the last
bars are taken away once. The MonStats flags are the UI thread's own copy (taken when the game thread has read the
table again), so the walk takes no lock. Prime evils within 40 subtiles (kept until 60) go on the boss bar with their MonStats name (loader
localization by string id). RuffnecKk's Floating Damage calls ProjectUnitToScreen from an UpdateCamera (0xB9B90)
hook instead; the UI callback needs no hook. MonsterHealthHUD (D2RMM) only restyles the hover bar's layout. A bar's frame goes by the monster's kind, narrowest first
(fixed 2026-09-28: champions had the uniques' gold frame): a boss by its MonStats flags; a minion (a unique's 0x10,
a Herald's 0x400) plain; a super unique gold; a champion blue, asked before unique because the client gives a
champion the unique bit as well (its handler of a monster's mods, 0x12CE00: 4 when the message says champion, then
8 for every monster that has mods); a unique or a Herald gold.
