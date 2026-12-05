# The map

Chests and items on the map, every enemy on it, what a read of an area sees, the named enemies read ahead, the
map reveal. The landmarks, the area names at exits and the rooms filled ahead have no note of their own: their
design is in their approvals (`notes/approvals.md`), the record's rows, CLAUDE.md's Layout (src/mapmarks.*,
src/roomfill.*, src/maploot.*) and their checklist items (37 to 40).

## Chests, unique, set and rune items on the map

Chests, unique, set and rune items on the map (2026-11-02; asked as "Add a new cheat for making chests visible on the
map. Also make a cheats to show: unique, set, and rune as different cheat options", "I want all of these to show as
icons only", "it's important that each cheat has a unique icon for what it shows"; the panel's Display section after Area
names at exits, `map_chests` with `map_chest_tier` "super" / "chests" / "openable", `map_unique_items`, `map_set_items`,
`map_runes`; the console's `chests`, `chesttier`, `uniques`, `sets`, `runes`).
- What is a chest (maploot.h, from the Objects rows): an object that opens for loot is one the player can select in its
  first mode (Selectable0) whose OperateFn makes a drop (the record: object operate dispatch); of those, a super chest
  has InitFn 57 (the sparkle), a quest chest a chest's name ("chest" or "casket" in its class) and an automap icon of its
  own (318), a chest a chest's name and the chest routine (4); the rest (urns, jars, baskets, caskets, bodies, logs, rock
  piles, Baal's lair's tombs, barrels, racks, Act 3's stashes, bookshelves, Wirt's body) are openables. 3.3: 2 super
  chests, 6 quest chests, 46 chests, 126 openables (180 in all; the picker's three choices show 2, 54 and 180 classes).
  Until 2026-11-03 the rule took only the routines that call the object drop themselves (and the racks), and left out
  seven classes (reported as "a few stashes in lower kurast that didn't show up on the map"): Act 3's stashes
  (JunglePillar0..3, OperateFn 51, whose drop comes by the object's event 10; rolled by the object groups 40, 42, 52, 64
  and 69 of 18 Act 3 areas, from the Spider Forest to Travincal and the Act 3 dungeons and sewers, and placed by 24
  Kurast layouts, Lower Kurast's slums among them), the bookshelves (Bookshelf1 / 2, 26: a tome or a scroll; 13
  layouts of Act 1's Barracks and Jail) and Wirt's body (33, Tristram). Every operate routine of the table was gone over
  (the record: object operate dispatch): the quest objects that hand over their quest's own item (the Inifuss tree, the
  Malus, Lam Esen's Tome) stay out, with the exploding barrel, cow and chest (no drop) and the Countess's chest (not
  selectable).
- A super chest is a unit's too (fixed 2026-11-02, the same day: until then Lower Kurast's never counted as one, and
  "Super chests only" showed nothing there). A layout's unique chest (PlaceUniqueChest) is made, as its room is filled,
  into an ordinary chest class of its act's list (Lower Kurast's JungleChest / JungleChest2) and given the sparkle, the
  unit's byte +0xC8 that InitFn 57 sets too (the record: sparkle, layout placeholders). The server's read of an area
  carries the byte (game.cpp object_sparkle), and a chest or openable with it is a super chest (maploot.h with_sparkle);
  the client is never told it, so a mark the client made first is made a super chest by the server's read and stays one.
  The byte must read as the game gives it (0 or 1 on what opens for loot, 1 on the classes of InitFn 57: sparkle_holds),
  else a warning, and the classes alone say for the rest of the session. The read's line counts them ("chests: level N:
  ... K objects that open for loot (S super chests)").
- What the game throws away as it lets a room go (fixed 2026-11-03, reported as "there are some chests that show up in
  bloody foothills that don't exist"; the record: a unit taken off the server). The server saves an object of a room it
  lets go only when the object's class has Restore and its level's record keeps its units (SaveMonsters), and it never
  fills that room's objects again; the rooms built ahead for a read go some 5 s later. So an object of a class without
  Restore, or of a level that keeps none, was read, marked, and gone before anyone came near. 3.3: Barrel3 ("barrel
  wilderness", class 419, OperateFn 14, a grey chest under "Everything openable") is the one class that opens for loot
  without Restore; the object groups 103 (with Barrel2) and 105 (with the well) roll it in the Bloody Foothills, the
  Frigid Highlands and the Arreat Plateau (110 .. 112), and three of the Barricade layouts place it (NorthHouse9,
  WestHouse7, SharpToothDC; PrisonDC.ds1 has one too and no lvlprest row uses it). The levels whose record keeps no
  units are the five towns (never read ahead), Harem Level 1 (read ahead until then: its one layout, Harem2.ds1, has
  six torches and seven braziers, nothing that opens for loot, no monster) and the null level; no level is filled ahead
  now whose record keeps no units (roomfill.cpp, maploot::level_keeps_units: the chests, the enemies and the rolled
  landmarks alike; the tick reads maploot's rows under any of the map's switches that fill an area). Now (maploot.h
  kept_when_let_go): such an object is left out of the server's reads
  ("... K objects that open for loot (S super chests; F more the game throws away as it lets their rooms go, drawn only
  while near you)") and drawn only while the automap's pass hands it over (its room near the character: the server
  keeps it as long), from the client's own sight, by its id, for two of the automap's draws after the last time it was
  handed over ("chests: object class 419 (level 110) is one the game throws away as it lets its room go (its class has
  no Restore) - its icon is drawn only while it is near you"). The classes' Restore (+0x131) and the levels' SaveMonsters
  (LevelDefs +0x94, through the loader's LevelDefs rows of 0x9C bytes; without them every level is taken to keep its
  objects, with a warning) are read once a bank (the log: "map: bank N: what the game throws away as it lets a room go -
  1 classes that open for loot have no Restore (Barrel3), and 7 of 138 levels keep no object ..."). And a read of an
  area's objects now takes away the marks of its level in the rooms it went over (built and filled) that it did not find
  ("chests: object class N (level L) is no longer where the server's read of its room looks - its icon goes"), as the
  items' and the enemies' reads do; the rooms the game has built and not filled yet count as not read for all three
  (roomfill.cpp units_of: a room let go and built again gets its saved units back in the fill pass's frame step). The
  console's status counts both ("N gone from where a read looked; F the game throws away as it lets their rooms go (K
  near you, drawn now)"). No new hook, no new game call: the loader's rows, and reads of the server's units as before.
  Left as the game has it: the room fill ahead takes those barrels away from the rooms far from where the character
  enters (made by the game's own fill, then thrown away by its own unloader before anyone came), where the plain game
  makes them as a player first comes near; ExplodingChest100 (a trap, Restore 0, not loot) the same in those three
  areas. The Act 4 TrappedSoulPlaceholder (369) has no Restore either; it is a placeholder.
- Where they come from: an area entered is filled ahead (the named enemies' "Fill and read", for every area but a town)
  and its objects read on the server thread; a chest the client knows (the automap's pass hands its objects to the hook)
  updates its mark, and one seen open (mode not 0) loses its icon for good (a chest does not close); an area entered
  again is read again. The client is never shown an opened chest's mode in the automap's pass (its object state packet,
  0x0E, is a stub `ret` in 3.3: reported 2026-11-03, "when opening chests that are marked on the map, they are not
  removed from the map"), so the opening is taken from the server: the object drop (0x5930B0) runs inside the operate
  routine after its mode setter (the chest's 0x58E2F0: 0x34E5F0, then 0x5930B0) and calls the drop core with the object
  as its source, whose hook then has the area's objects read again at the next server frame ("chests: level N: an
  object opened (it dropped) - ..."). A stash's drop comes by its event 10 some frames after the click, with the stash
  as the drop core's source: its icon goes then. What makes an item of its own (a rack, a bookshelf, Wirt's body)
  makes it without the drop core, so the item creation hook says it (maploot::item_made, under the chests' switch: an
  item made on the ground, mode 3, for an object or for no unit, the racks' makers naming none), and the area's
  objects are read again the same way (no new hook or game call: the request's +0x00 and +0x24, read as loot.cpp reads
  them). An object that opens without making an item (a barrel that makes a monster) keeps its icon until the area is
  entered again. Items: the server's items on the ground (mode 3 or 5) of the area the character is in, read from
  its built rooms when the drop core's hook says something dropped (one read a server frame at the most), an area is
  entered or a switch changes; the client's items on the ground the pass hands the hook; the pick-up routine's notice
  (the hook on its call of the item notice, 0x471E69; until 2026-12-04 the notice's hook, by its return address) takes
  an item's icon away. A read of an area drops the marks of its items
  no longer on its ground, but for one the client sees there.
- How they are drawn: once a draw, at the local player's own call, the marks of the automap's layer (a level's layer
  from its record, cached for the draw). A chest's icon is the automap's own tile (tileset 0's chunks, a cell's chunk and
  frame) at the place the list draw would give an object's icon at its pixels (the key the unit cell add makes, then
  cell_place: the arithmetic and the options the harness checked against the game's own list draw), opacity 1.0, the
  openables tinted grey (0.55, 0.55, 0.6). An item's icon is the plugin's (56 x 56 pixels), centred on the automap's
  point of its pixels (map_point, inside the view's rectangle) as the marker draw centres a cross, at the view's +0x38
  scale. In legacy graphics, or when the icons did not load, the white cross (frame 6) tinted in the item's text color
  (gold 199/179/119, green 0/252/0, orange 255/168/0).
- The plugin's icons (mapicons.h): painted at the plugin's load (4 samples a pixel, a dark outline), written in the HD
  sprite format (the record: HD sprite file), registered with the Resource service (data/hd/global/ui/d2rloader/
  cabbycodes/mapicons/<unique|set|rune>.sprite and .lowend.sprite, the same 56 x 56 in both; refused with OwnerInactive
  while the plugin loads, they are registered again from the worker), and loaded by the game's sprite loader once an
  item switch is on in HD graphics and an area of a game has been entered (the UI callback; three tries 5 s apart),
  each checked to be one frame of 56 x 56. They are let go as the game ends (GameLeft, on the UI thread where they were
  loaded, else at the next UI callback: the loader with an empty name), so none is held at the menus: the first run
  (1.2.3 of 2026-11-02, loaded at the main menu and never let go) ended with two assertion boxes in d2rloader.log,
  "s_loadedSpriteAssetPool.IsEmpty()" (D2PrismUI.cpp:230) and "!m_allocCount" (bitmap_allocator.h:29), between the
  routine s_StatsPool box and the four object-pool ones. Closing the game's window in the middle of a game, before
  GameLeft reaches the UI, can still leave them held.
- Nothing is written, and no new hook: the automap's draw hook, the drop core's, the pick-up's notice's (the item
  notice's until 2026-12-04), the room fill.
  sites.cpp reads the sprite draw, the crosses' object and size, the options' layout (the tint constant, the opacity,
  the frame), the tileset's chunks and offsets and a cell's arithmetic from the marker draw, the list draw and the
  crosses' set-up (two new read-only signatures), and the HD sprite's frame count and size from the getters it calls;
  without any of it the four switches are greyed. Checked without the game (scratchpad harness, 2026-11-02): 132 of 133
  sites usable (the unit lookup's two copies), the facts as above; the game's own list draw and marker draw run from the
  dump with a stub for the sprite draw, 40,000 places as maploot.h works them out.

## All enemies on the map, and the names off

All enemies on the map, and the names off (2026-11-03; the panel's Display row is "Enemies on the map", its switch still
`map_named_enemies`, with the picker `map_enemy_tier` "named" / "all" and the checkbox `map_enemy_names`; the console's
`enemytier`, `enemynames`). Under "All enemies" every hostile monster that is not named gets the enemies' dot, never a
name: minions and an area's ordinary monsters. The client's: each monster
the automap's pass hands the draw hook that is an enemy by the server's rule below and that its hostility test calls
an enemy, outside a town, kept by id where it was last drawn (g_plain, 32,768 at most), let go for good when seen dead.
The hostility test alone let critters through (a neutral is on no one's side: Act 3's snakes and parrots) and, in a
town, every monster (reported the same day: "there are npcs in the towns that are showing up on the enemies map. In act
1 there are chickens and cows that show up. Act 2 has lots of small scarabs walking around on the map. Act 3 has one
human model walking around that shows up on the map. And Act 5 has some dots on the map that I can't find models
attached to, near Malah": the chicken (the monsters' side, not attackable), the cow, Act 2's bug and scorpion, the
character's own mercenary, the injured barbarians on Malah's cots and the town's barbarians; the NPC rows were left out
already). The server's: the same read of the area's monsters as the
named ones (roomfill.cpp hands every live one), an enemy by its MonStats row (mapmarks.h server_enemy: Align 0 at
+0x87, not an NPC, and its MonStats2 row's isAtt, +0x05 & 2, through MonStatsEx at +0x4C: the traps, spawners, hydras and
effect monsters have none; checked over the compiled rows, 592 of 751 classes). An area's newer read replaces its marks
in the rooms it went over, but for one the automap draws now (a mark elsewhere stays: its room let go, its monster saved
with its id). The names checkbox leaves the named enemies' names unwritten (their markers stay).
The markers (asked the same day, "I want red dots instead of crosses", then "the dots for normal enemies are too small.
Instead of a size difference maybe put an orange border around the named ones") are the plugin's red dot, mapicons.h
kEnemy (enemy.sprite), and for a named enemy the same red disc ringed in orange, kNamedEnemy (named.sprite), beside the
item icons, centred on the automap's point by the game's sprite draw at 0.58 of their 56 pixels (the dot some 19 pixels
across at the automap's own scale; the ringed one 32, its orange band some 5 wide, widened the same day after "the
orange ring is not noticable enough, make it larger"; maploot::enemy_dot); loaded once a game is entered when the
enemies' switch or an item switch is on, and let go with the item icons. In legacy graphics, or before they are loaded,
the automap's red cross, one size for both.

## What a read of an area sees

What a read of an area sees (2026-11-03, after "the enemies only show within a small proximity with the user instead of
for the whole area"; the record: the server's room unloader, a unit taken off the server). The server lets a built room
go once no client has had it for eleven of its unloader's passes (every 12 frames: some 5 s), each unit in it saved (but
an object the game does not keep: the record, a unit taken off the server; the chests' "What the game throws away") and
freed, and builds it again as a player comes near, the units made again from their records (a monster with its id, an
object or an item with a new one). The rooms roomfill builds for a read stand at no player's level, so they go some
seconds after the area's first read. Until then every later read (the area entered again, any switch changed in the
panel: roomfill::arm) saw only the rooms near the character and took away every mark it did not see: switching "All
enemies" (or the names, or anything) on in an area left only the nearby enemies, and the chests switched on in an area
read before (2026-11-02's "a range for chests to appear") came only near. Now:
- every read hands over the rooms it went over (mapmarks.h RoomBox: a DRLG room's tile place, +0x60 .. +0x6C, times five,
  as the game's own test 0x3605B0 takes it after 0x334ED0), and a mark (named, other enemies, items, and from the same
  day's "chests that don't exist" the chests) is taken away only when it stands in one of them (in_rooms: a path's pixels
  back to its subtile) and the read did not find it; a room built and not filled yet is not one of them (its saved units
  are not made again yet); two reads of a level waiting for the same draw are merged (the older's finds outside the
  newer's rooms kept);
- an area's full read (its rooms built, filled, all read: the first entry's) is made again when a switch asks for more
  than its last full read brought (roomfill's Done.read: the landmarks, the named enemies, "All enemies", the chests):
  the rooms let go are built again, the game's fill pass makes their saved units again (its second branch, for a room
  whose state comes back filled; roomfill waits for both bits, sites::FillFacts monsters_bit), and everything is read;
- the chests are known by their place (level and pixels), not their object's id, which the server changes as it makes
  them again: a mark read before its room went would stay closed beside the new one, and an opened chest's icon stayed;
  a picked-up item takes a mark of the same place with it (an item made again has a new id too).

## Named enemies read ahead

Named enemies read ahead (2026-10-03; asked as "the cheat for showing named still requires us to get close for them to
show up, which is unacceptable"). A random unique, a champion and a Herald exist nowhere before the server fills their
room (its random monsters, 0x503790, made with the room's own seed when the fill pass first fills it), and the client
knows only the monsters of the rooms near its player. So under the switch roomfill.cpp fills every area but a town as
it is entered (the landmarks' mechanism: the server's rooms built, a few a frame, for the game's own fill pass, which
populates them with no look at the players; a far room's monsters then wait where they stand, as the server updates
only the rooms near a player), and reads the monsters in the area's built rooms: every live one that is named by the
map's rule (no minion, no NPC, none of the local player's pets) is handed to mapmarks with its place and its name. The
name is the one the client's naming handler gives it, worked out from the server's copy, which carries what the client
is sent (the record: client: a monster named): a Herald's "HeraldName" + its tier stat, a super unique's row, a
champion's type by its mods and its monster's name in the champion format, a random unique's prefix, suffix and on a
coin appellation picked from its name seed in the game's three lists (the bank's data tables), composed with the
game's formatter (mapmarks.h format_name; grammar tags as the game resolves them in German, French and the rest). A
boss by its row, and anything the handler does not name, has its monster's name. The marks wait under the marks' lock
for the automap's next draw, which knows the level's layer (0x32C200), and take over a layout spot of the same name;
when the client draws the monster itself its place and its name are the client's from then on (a name worked out
otherwise is a warning, "named enemies: monster class N (kind K) was marked ahead as "A", and the client names it
"B"", counted in the console's status). An area entered again is read again, from the rooms the server has built
now: a monster no longer among their monsters (killed, or gone) loses its mark, unless the client draws it now; a mark in
a room the server has let go stays (What a read of an area sees); a monster seen dead is kept off by its id. Not
covered: what the game makes only at an event (the Chaos Sanctuary's seal bosses, spawned as a seal is opened, and
Diablo; Baal's waves): it does not exist before. sites.cpp reads all of it from the naming handler and its mod loop,
the picker and the seed routine (NameFacts; the champion table checked to be the handler's own mods). Checked without
the game (scratchpad harness/, 2026-10-03): the facts over the dump (seed +0x18, mods +0x20, super row +0x2A, five
champion types, formats 1721 / 1722 / 11072, lists at +0x1950, 0x18 apart); the game's own formatter against
format_name on 52,000 cases of every language's real formats and name parts, none off; the game's own picker with the
handler's coin against unique_picks on 28,089 seeds over three sets of list sizes, none off.

## Map reveal

Map reveal: on the UI thread (the UI pump), under the switch, when something says the player may stand in an area
not revealed yet (mapreveal::arm: the loader's LevelChanged with its level, ActChanged, GameJoined, LocalPlayerReady,
PlayerResurrected; a switch or number changed in the panel or the console), from then on every frame until that area
is done, and once a second besides: the client player's level (path room ->
DrlgRoom -> level; its DRLG's +0x838 must be the automap callback, which only the client's DRLG has). An area that
cannot be started (no character in a level yet, the character not yet in the level the loader announced, the automap
on another layer) is looked at from frame to frame for 10 s, then once a second. When the active
automap layer is that level's layer (the update 0xD4310 switches it shortly after an area change; waiting means no layer
is switched), each room of the level's list goes through CreateActiveRoom and the automap callback (force), about 3 ms
a frame, the list walked again from the level each frame (only a count is kept, so a freed level is never read). A
level is done once per client DRLG (a new act makes a new one); the game's automap save keeps the rest. The flood
fill 0x1FB050 and D2RCore's `revealmap` reveal everything connected (an act, about 1 s per MapSense) rather than the
area, and MapSense moved its act-wide reveal off room building for the cost; one area at a time stays small.

## The icons' sizes

The icons' sizes (2026-11-09; asked as "add a slider to adjust the size of the icons shown on the minimap. Separate ones
for boss, regular enemy, and item types"; the panel's Display section, under the enemies' picker and after the item rows;
`map_named_icon_size`, `map_enemy_icon_size`, `map_item_icon_size`, percent of the icon's own size, 25 to 300, default
100; the console's `iconsize named|enemy|item <percent>`). Three sliders: the named enemies' ringed dot (bosses, uniques,
super uniques, champions, Heralds), the other enemies' dot, and the unique, set and rune items' icons together. The
factor multiplies the scale the game's sprite draw is handed (the dot's 0.58 of the view's +0x38, the items' the view's
+0x38), the place still centred on the automap's point as the marker draw centres a cross (maploot.h centred); in legacy
graphics the crosses the same way (the marker draw's scale for the enemies' red cross, the sprite draw's for the items'
white cross). A named enemy's name is drawn by the game's name draw, centred above the point it is handed: a dot larger
than its own size hands it a point raised by what the dot grew above the point ((factor - 1) x the ring's reach, 0.49 of
the dot's 56 pixels at 0.58, or half the cross's height), so the name stays clear of the icon; smaller, the name stays
where the game puts it. The chests keep the automap's own tiles at the game's size (not asked). The slider shows each
value as it moves; the file is written once it is let go ("Named enemy icon size on the map 150 % (panel)").

## A picked-up item's icon at once

A picked-up item's icon at once (fixed 2026-11-09; reported as "sometimes picking up a unique or rune takes a little bit
before the map updates for some people"). The pick-up's notice (the hook on its call of the item notice, on the server thread) hands the
item's id to the automap's next draw, which takes the mark away; but the pick-up tells the client in packets (0x0A off
the ground, then 0x9C / 0x9D in the inventory or on the cursor) that the client reads at the start of its next frame,
so when the notice came after the client's packets of a frame and before its automap draw, the automap's pass still
handed the item over as lying on the ground, after the local player's call in the same draw or in the next one, and its
icon came back for good: only the area's next read of its items (the next drop, the next area) took it away. Two
changes, no new hook or call:
- a picked-up item is held off the map (maploot.h picked_held) while the client still has an item of that id on its
  ground, two seconds at the most: the pass's sight of it, and a read of the area made before the pick-up, do not mark
  it again; once the client has it in the inventory (or none of that id) it is let go, so an item dropped again is
  marked again;
- a draw takes the server's reads first and the pick-ups after them (a read of a server frame before the pick-up still
  had the item on the ground; the pick-up is the later word on it).
And once a second (the check below) a marked item that the game has off the ground goes as for a pick-up (maploot.h
taken_off; "items: N marked items no longer on the ground, as the game's own units say (no pick-up's notice came) - their
icons go"): for a notice that never came (another plugin's pick-up, the pick-up's notice's hook refused). An item the game does not
have now (its room let go, the item saved) is left as it is.

## Marks of monsters the game has no more

Marks of monsters the game has no more (2026-11-09; asked as "someone using the Boss Level Reset mod which can reset
enemies in town, there seems to be a cleanup issue where enemies are removed from the area but the icons / labels
persist. We should have something that checks for removed enemies and removes them if they are gone"). The mod itself
could not be found to read (not on Nexus or GitHub by that name); the check does not depend on how a monster goes. Until
then a monster's mark went only when the client saw it dead, or, for a mark read from the server, when a read of its
room lacked it (a mark the client made never went that way, and a mark in a room the server had let go stayed, its
monster taken to be saved with the room). A monster freed by a mod (or killed out of the automap's sight) left its mark
and its name standing for the rest of the game.

Now once a second (the tick, server thread: `st.ticks % 25 == 13`, perf's "map marks checked"), while Enemies on the map
is on and anything is marked: the ids of what the game has, read where the game keeps it (no call): its live monsters
(the game's lists by type, 128 buckets by id & 127 at game +0x2630, linked at +0x158) and the monsters it keeps of the
rooms it let go (game +0x1B0: a list per act of the rooms' records by place, a room's next +0x20, its monsters' records
+0x10, a record's id +0x0C and next +0xD0: the ids the room's fill gives them again; one saved dead, flag 4 at +0x18,
comes back a corpse; the room population 0x503790 makes them again, then unlinks and frees the room's whole record, so a
walk never meets a freed one). A mark of a monster that is in neither alive goes (mapmarks.h mark_gone): a named one and
its name, another enemy's dot, and the reads waiting for the automap's next draw lose it too; not a mark the automap
draws now (in this draw or the one before: the client has the monster), not a layout's spawn spot (no monster yet: it
goes as before). A dead one (a corpse in the lists, or saved dead) is noted as one seen dead is (its id, and a layout's
spot of its name, which then does not come back in this game); one the game has no more at all (a mod took it away) is
not, so the spawn spot of a boss a mod will make again comes back with its area's layout. The log: "enemies: N named and
M other enemies' marks let go - D died out of the automap's sight, G are gone from the game (it has X live and keeps Y
with the rooms it let go) - the first "NAME" (level L)", the first four; the console's status "N enemies' marks let go
as their monster died out of sight or was gone". sites.cpp reads both layouts from the code (sites::ServerUnitFacts: the
server's lookup by type and id 0x48FE80 and its getter by type 0x4925B0; a monster's record as its room is let go
0x505090, the room's records 0x505000 -> 0x504EE0), checked over the dump (scratchpad harness, 2026-11-09: the offsets
as read by hand; the two readers over fake lists laid out by them). Without them nothing is checked (a warning at
start), and the marks behave as before. The new monsters the mod makes are marked as any are: by the area's read as it
is entered (from the rooms the server has built then), by the client's sight as they come near.
