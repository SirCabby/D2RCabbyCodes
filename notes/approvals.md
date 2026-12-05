# Approvals

New game calls or hooks need Joshua's approval before they go in (CLAUDE.md, Rules). These are the approvals, in
the order they came: what was asked, what he chose, and what may be hooked, called and written; nothing beyond
them is approved. A new one goes at the end.

Approved 2026-09-28, all on the server thread: for cannot be cursed the two curse steps hooked; for infinite gold the
vendor payment hooked; for the home town (asked for as the town a town portal leads to) three hooks (a town portal's
cast, the town end maker, a portal's use) and, inside them, four of the game's routines called: an act made for the
game, the move to a level, the waypoint test, and D2RCore's setter of an object's destination (the one write: the portal
beside the player is told where it leads).

Approved 2026-09-29: a fourth hook for the home town, the server's handler of a dead player's wake request, after whose
own work the move to a level is called as a portal's use calls it (the act made first); and, after the crash of that
day, a fifth, the plugin's one hook on a routine of the client (UI thread, it only reads): whether the client goes
through a town portal ahead of the server.

Approved 2026-09-29 for the NPC item services (asked as "larzuk will socket items without completing the quest for it,
allowing for infinite socketing"; Joshua chose "menu hook + table byte" and all three services): one hook, on the client
(UI thread), the NPC menu's opener, and inside it one routine of the game's called, the one the client's quest row of
the NPC names (it writes the NPC's menu); on the server no hook and no call, the byte above.

Approved 2026-09-29 for infinite cube ingredients (asked as "items will no longer be consumed when creating the new item
... place them back into the player's inventory, or drop onto the ground if no space permits it"; Joshua chose
"ingredients + sockets"), all on the server thread: three hooks, the cube's product routine (it marks a transmute), the
item free (it acts only on the product routine's free of an ingredient used up) and the free of what is in an item's
sockets (only on Clear Sockets' call), and, inside the first once the game's own is through, the routines the quest
reward giver hands an item over with: the grid of an inventory page, a free spot in it, the inventory's move, the client
notice, D2RCore's charm test and the refresh of what the player's items give; with no room its drop at the feet (the
item's flag, page, body location, mode and place set, the player's place and room, a free spot on the ground, the item
put there); and in the socket hook the product routine's own way to take socket contents out and keep them (the first
item of the item's inventory, taken out, and the same setters).

Approved 2026-09-29 for a superior item's kind under perfect rolls (asked as "I don't think superior items are always
rolling with max stats added to them"; Joshua chose the hook, "Damage + attack rating" for a weapon, and perfect rolls
as its switch), on the server thread: one hook, the game's test whether a superior kind goes on an item, whose one
caller is the superior step; inside it the test's own original is asked about the other kinds the step picks among.
Nothing else is called, nothing written.

Approved 2026-09-30 for god mode (asked as "we should hook the methods in the game that decrease player health and
negate the effect. This should not need to be scanning every frame for performance reasons, and we don't need the refill
logic"): one hook, the protected-stat test that D2RCore's four stat writers ask before they lower any value (any thread;
answered "may not go down" for a player's life under the switch, else the original). God mode no longer writes the
game's no-damage switch and does nothing in the tick. The same day (Joshua: "the life should be allowed to go down if
life is above the current max", then "I don't like work having to be done on every tick"): a life above its top goes
down to it, the game's own setter called inside the hook on the unit the writer is at (its rdi) and on the writer's
thread (the one write: that unit's life, to its top); nothing is noted in the tick.

Approved 2026-09-30 for best affixes (asked as "the perfect rolls paired with best affixes cheats didn't produce a
sacred targe with +45 all res, instead giving me 30 all res"; Joshua chose the hook with the game's kind kept, for
paladin shields, orbs and grimoires alike): one hook, on the server thread, the automatic affix's picker (the affix
picker's twin with an AutoMagic group), whose one caller is the generator; it calls its original and answers another id
of the same group, which the generator writes and applies itself. Nothing else is called, nothing written.

Approved 2026-10-01 for identify on pickup (asked as "add a new cheat to automatically identify items on pickup"; Joshua
chose the notice hook, and pick-ups only): one hook, on the server thread, the item notice (what tells the clients where
an item went, 124 callers), which acts only on the pick-up routine's own call (its return address); inside it one
routine of the game's called, the identify routine an Identify scroll and Deckard Cain call, with their argument: before
the notice for an item the pick-up put on the cursor, after it for any other place. It writes what identifying an item
writes (the item's flag, a unique or set item's Chronicle entry), nothing else.

Approved 2026-10-01 for passive mercenary and minions (asked as "add a new cheat that turns merc and minions passive so
they don't attack enemies"; Joshua chose the enemy test gate and two switches): three hooks, all on the server thread:
the AI dispatcher (every monster's AI tick; for a pet of the local player's whose switch is on it marks the thread for
the length of the tick), the enemy test (every way an AI finds a target asks it; answered "not an enemy" while the mark
is up) and the getter of the kind of target kept on a monster (answered none while the mark is up). Nothing is called
but the originals, nothing written.

Approved 2026-10-02 for permanent revives (asked as "add a cheat so that necromancer revived minions don't time out and
stay until death"; Joshua chose the timer dropped, and Revives only): one hook, on the server thread, the killself
monster mod's timer (the end of a revive's time; a Decoy's and a Reanimate As monster's too), whose original is not run
for a revive of the local player's under the switch; inside it one routine of the game's called, the pet lookup the
original's pet removal asks first (read only). Nothing written.

Approved 2026-10-02 for named enemies and landmarks on the map (asked as "add a new display option to show named enemies
on the map as well as shrines and other landmarks that usually require a close distance to appear on the map"; Joshua
chose the unit-draw hook with spawn spots, uniques, super uniques, bosses and Heralds, two switches, and for landmarks
"only the landmarks normally shown on the map that usually require distance to draw, such as waypoints", then waypoints
and object icons from the area's layout only, no look at the objects the client knows): named enemies, one hook on the
client, the automap's draw of one unit (the thread that draws the automap, the UI thread), after whose original the
game's own routines are called: the transform of a point to the automap's screen, the marker draw, the name draw and the
client's unit name (which rebuilds the name it caches in the monster's data, as it does for the game's own NPC names);
nothing written. Landmarks, no hook: on the UI thread, inside the map reveal's area pass (whose rooms are built with
CreateActiveRoom also when Reveal the map is off), the game's per-tile add for the floor tiles the automap's tile table
gives the waypoint's cell (it marks the tile as on the map), and the automap object list's insert for a layout object's
icon with the key the game gives a seen object: the game's own routines, on the thread the game itself does both on,
writing what its own reveal writes (saved with the map). The same day, "the named on the map should also show regardless
of distance like the landmarks cheat works": a named monster the automap has drawn keeps its mark where it was last
drawn, however far the player goes, until it is seen dead (no new hook or call: the same draw hook and drawing calls). A
random unique or a Herald cannot be shown before the server makes it: a room's monsters are made as the room is first
activated near a player (0x503790). Then "looks like we're missing champions from the boss list": champions are marked
too (their monster's name, in the game's champion blue, text color 3, once for a pack's members close together in a
draw).

Asked the same day for area names at exits ("let's add another display option to show area names for transition points,
such as cave entrances or area zone lines"; a third switch, `map_exit_names`): no new hook and no new routine called -
the area pass's room building (the rooms CreateActiveRoom builds link themselves to the areas next to them), reads of
what it makes (a room's near rooms, warp links, preset units, collision map), and the named enemies' draw hook with its
transform and name draw; nothing written. And, reported the same day ("a sparkle chest icon that didn't show up on the
map until I got close to it in the Flayer Dungeon Level 3", "the entrance to sewers level 2 also isn't showing up on the
map"): the landmarks read a built room's own preset list (they read the preset part's, which the build empties of the
room's units: Khalim's Brain chest and most other rooms' never came), and the sewer stairs of a layout go on ahead (the
game's rule shows them only once the lever opened them).

Approved 2026-10-03 for the shrines the game rolls ("we need to make sure we're not changing shrine placement beyond
vanilla, but all areas need to be able to get shrines, and I can't tell you each area one by one, you need to solve this
yourself for all areas"; Joshua chose "Fill on area entry"): a rolled object exists nowhere before the game fills its
room, and which ones an area rolls goes by the order its rooms are filled in (the record: object groups), so no reading
can say them ahead. On the server thread (the tick), as the character enters an area whose object groups can roll an
object with an icon, each of its rooms not built yet is built with the game's CreateActiveRoom (the call the map reveal
makes on the client's side, here on the server's DRLG), a few a server frame; the game's own fill pass then fills them
(no fill is called). Their objects are read, and those with an icon put on the automap as the landmarks put theirs on.
Placement is the game's rolls and rules; the order is the area's room list's. The server lets these rooms go as it lets
go every room no player is near (its unloader: the record), its units saved, and makes them again with the room when a
player comes near.

Approved 2026-10-03 for the experience multiplier (asked as "update the experience cheat to go higher, 1000 if possible.
Also make sure the exp also works for the mercenary so they level up with me better"): the cap raised from 50 to 1000,
and one hook, on the server thread, the hireling experience award (0x44F480; the kill exp region's three calls are its
only callers), which scales the local player's mercenary's gains under the same switch and multiplier; nothing of the
game's is called inside it but the original and a read of the receiver's experience through the stat helpers. Both
writers add the gain to a 32-bit total (the player's caps it at the level-99 figure with an unsigned compare, the
hireling's doubles the amount and has no cap of the total), so both hooks keep a scaled gain below the room the total
has left: a sum past 2^32 would wrap and lower it. The hireling's gain also keeps its callers' own ceiling (0x7FFFFF):
its writer walks the level up with no bound but 98 and the level setter none at all, so an unbounded award would take a
fresh mercenary to 98 in one kill; within the ceiling one award bursts at most a few levels past the player, where the
game's own entry gate (no gain at or above the player's level) holds it until the player passes it.

Approved 2026-10-03 for ignore item requirements (asked as "add a new cheat to ignore requirements from items so that a
level 1 with no stats could use anything"; Joshua chose the hook with a refresh at a switch, class-only items kept with
their class, and the mercenary too, under its own switch): one hook, on any thread (the client's calls, the server's,
D2RCore's), the game's requirement test (0x36BC50), which for the local player (the server's unit or the client's copy),
or its mercenary (the server's by its AI record's owner, the client's copy by the client's pet list), under its switch
answers as if level, strength and dexterity were met: the three flags it hands back say met, and a no is replaced by the
routine's later tests asked again the way it asks them (the identified flag, a tome's quantity, the restricted-socket
test 0x376110 called as the routine calls it, the class against the item type's row and, for a hireling, its Hireling
row: reads of the game's data tables). Nothing written. When a switch changes in a game, the tick has the game work that
unit's items out again with the cube's refresh (0x470C90), the mercenary found by the server's lookup of a player's pet
of a type (0x4FF1A0, the one its handlers of the mercenary's gear ask).

Approved 2026-10-03 for the experience multiplier at a kill's full worth (asked as "the experience boost to 1000x still
doesn't feel like it's really that high, I wonder if we're hitting some sort of cap that we need to look at"; Joshua
chose both of the game's reductions skipped): two hooks, on the server thread: the kill's experience for one receiver
(0x44ECE0; the kill experience routine's three calls are its only callers), which for the local player or its mercenary
under the multiplier calls its original with the monster's level taken to be the receiver's own (the level penalty then
hands the whole amount back) and marks the thread for the length of that call; and the ExpRatio getter (0x3009D0; both
its calls are in that routine), which while the mark is up answers the whole ratio (2 to the power its level 0 gives).
Nothing is called but the originals, nothing written.

Approved the same day for named enemies on the map (asked as "the cheat for showing named still requires us to get close
for them to show up, which is unacceptable"; Joshua chose "Fill and read"): under its switch the landmarks' room fill
(the game's CreateActiveRoom on the server for an area's rooms not built yet, filled by the game's own pass) for every
area but a town, then reads of the server's monsters in those rooms on the server thread (their kind, class, place, name
seed, mods, super unique row, a Herald's tier stat through the stat helpers); their names worked out from the game's
tables and strings as the client's naming handler works them out. No hook, nothing written, no routine called but the
room build already approved.

Approved 2026-10-06 for enemies without immunities and without affixes (asked as "add a new cheat to remove enemy
immunities, and another one to remove all enemy affixes"; Joshua chose an immunity counted as 0 % over 99 % or 75 %, and
the champion types kept), both on the server thread: one hook, the routine a hit's resistance step hands the defender's
resistance to first (0x44F6D0; its one caller the step, 0x4523E0, which D2RCore's wrapper calls first), whose answer for
a monster that is not yours is at most 0 when the resistance (or the monster's base) is 100 or more, its own original
called and the base read through the stat helpers; and one hook, the mod add (0x4995E0; 34 callers and D2RCore's Herald
code), which for a monster that is not yours does not run its original for an affix: a MonUMod row with a unique pick
weight (read through the loader). Nothing else is called, nothing written.

Approved the same day, after the affixes stayed ("the affixes are still on the enemies in the hover bar": the rollers
write a unique's affixes into its list themselves, never through the add; Joshua chose both hooks offered): one hook,
the test every roller asks of a candidate mod (0x4A1E50: the game's roller of a random unique's, a super unique's extra
ones, a Herald's through D2RCore and D2RCore's own Herald modifiers, a terror zone's extra mod), answered no for an
affix on a monster that is not yours; and one hook, the routine every maker that writes a monster's nine mods itself
calls to run their makers (0x49E860), which first takes the affixes out of that monster's list (the one write: its own
list, the others kept in order; and, reported the same day as "some uniques were just removed. The map cheat shows them
there but I didn't see them appear", a list left empty keeps mod 13, which does nothing: the game tells the client a
monster's kind only when its list has a mod, and the client names a unique only then).

Approved the same day for the hover ("I'm still seeing immunities listed"): one hook on the client (UI thread), its mod
loop (0x1DF980, run at the end of its monster init, at its class change and at packet 0x57, after it has set a monster's
resistances), after which an immunity of a monster that is not yours is 0 in the client's copy (the one write: those six
stats of the client's copy, which the server never reads).

Approved 2026-10-23 for the panel past an overlay that takes DXGI's Present (a customer's RTSS; Joshua chose "Hook
game's present"): one hook, the game's present routine pm_dxgi::Instance::Present (0x109F4C0), on the thread that
presents; it reads the swap chain at its record's +0 and calls nothing of the game's but its original, and while the
panel's DXGI Present hooks are passed by (8 frames in a row with no present through them) the panel and the health bars
are drawn into that swap chain before the original runs. Nothing written.

Approved 2026-11-02 for chests, unique, set and rune items on the map (asked as "Add a new cheat for making chests
visible on the map. Also make a cheats to show: unique, set, and rune as different cheat options", then "I want all of
these to show as icons only" and "it's important that each cheat has a unique icon for what it shows. I approve sprite
draws"; for the chests "a dropdown picker to select from super chests only, all chests, all openable"; then the plugin's
own icons for the items, "Approve"): no new hook. Two of the game's routines called: its sprite draw (0x858510, the
routine the automap's own icons and crosses go through), inside the existing hook on the automap's draw of one unit, at
the local player's own call, on the thread that draws the automap - a chest's icon from the automap's own tiles (the
sparkle chest 318 for a super or quest chest, the coin chest 319 for another, the coin chest tinted grey for what else
opens for loot) where the game draws an object's icon, and an item's icon (the plugin's own: a gold star, a green gem,
an orange rune stone) centred where the game would draw its cross, in legacy graphics the automap's white cross tinted
in the item's text color; and the game's sprite loader (0x858990), from the UI callback, for the plugin's three icon
files, registered with D2RLoader's Resource service at the plugin's load under
data/hd/global/ui/d2rloader/cabbycodes/mapicons/: loaded once a game is entered, and let go as it ends by the same
loader handed an empty name, which releases what the object holds and loads nothing (2026-11-02, after the first run's
exit put two assertion boxes in d2rloader.log, "s_loadedSpriteAssetPool.IsEmpty()" and "!m_allocCount": the icons were
still held when the game shut its UI down). The chests are read ahead with the room fill approved for the named enemies
(CreateActiveRoom on the server for an area's rooms, filled by the game's own pass), for every area but a town, then
reads of the server's objects (id, class, mode, place, and the sparkle byte that makes one a super chest, unit +0xC8:
Lower Kurast's are ordinary JungleChests with it, see the record: layout placeholders); the items on the ground are read
from the area's built rooms on the server thread when something dropped (the drop core's hook), an area was entered or a
switch changed, and the item notice's hook (approved for identify on pickup) says when the pick-up routine took one off
the ground. Nothing written.

Asked 2026-11-03 for the named enemies ("update the existing show named npc cheat to also be a dropdown to give options
to show named, or show all enemies. Also add an option to show or hide the names on the map which should only be for
named enemies"): no new hook and no new routine called - every other enemy gets the same marker draw at a smaller scale,
from the same draw hook and the same server reads; the server's side tells an enemy by MonStats Align (+0x87) and
MonStats2 isAtt, read through the loader. Then "I want red dots instead of crosses" (2026-11-03): the enemies' markers
are a fourth plugin icon, a red dot (mapicons.h kEnemy, registered and loaded with the item icons, drawn by the same
sprite draw); then "the dots for normal enemies are too small. Instead of a size difference maybe put an orange border
around the named ones": one size, a fifth icon for the named (kNamedEnemy, the same disc ringed in orange). The same
day, "the enemies only show within a small proximity with the user instead of for the whole area": the server lets a
room no player is near go (its units saved) some 5 s after it is built, so the later reads of an area (entered again, a
switch changed) saw only the rooms near the character and took every other mark away; now a read takes away only marks
in the rooms it went over, and an area is read in full again (its rooms built again by the approved fill, the game
making their saved units again) when a switch asks for more than its last full read brought. No new hook and no new
call. And the map's icons are let go as the game's window closes (its WM_CLOSE, in the overlay's window subclass), the
same sprite loader with an empty name.

Approved 2026-11-03, after a customer on D2R Reimagined 3.1.0 had the map's switches greyed ("sites: automap: draw one
unit (marker and name) NOT FOUND"; Joshua: "go ahead and fix these hooks like you mentioned"). Reimagined's loader
edition bundles 36 plugins, Pyre's among them: the loot filter hooks the automap's draw of one unit (0xD76E0) as it
loads, Controller QOL Updates the two Show Items key routines, and Gem Bag UI checks the item notice's bytes before
every withdrawal and deposit (CheckExpectedBytes: the live bytes). Three changes:
- the map's hook moves to the marker decision (0xD78F0), which the unit draw asks first for every unit, with the view in
  rdi (a thunk hands it on, the return address checked): same thread, same calls inside, after the game's decision and
  before it draws that unit's own marker. The unit draw is read, never hooked;
- a routine another plugin's hook has taken (the loader's 5-byte jump over its entry, to code outside the image) is
  found by its signature less those five bytes ("its entry is another plugin's hook (a jump to <module>+0x..)"), read
  and called through that hook, never hooked: `entry_bytes` refuses bytes that are no longer the signature's;
- the item notice is hooked only once identify on pickup or a map item switch (uniques, sets, runes) is on, at the
  worker's bind or later from the watchdog (the loader writes the original's pointer before it enables a hook), and
  stays until the game is closed. Nothing else changes.

Approved 2026-11-07 for auto potions (asked as "add a new cheat that automatically uses a health potion as needed ...
also we'll need to do all this again for mana potions", with rejuvenations "used before a death hit lands"; Joshua
chose: what a running potion still has to give counted against the trigger (in 3.3 a second potion heals no faster
and the game deletes the stream once life or mana is full: the record, potion use callbacks and regeneration), a
lethal hit met with a rejuvenation as if drunk just before it (none spent when none would be enough), the server's
use request, and all three extras: potions for the mercenary, potions from the inventory grid, the drink sound). No
new hook. On the server thread, inside the tick and, for a lethal hit, inside the existing ExecuteEvents and
FinalizeDamage hooks: one routine of the game's called, the server's handler of the client's use-item request
(0x4F40C0, where a belt key's request and a right click's end), handed the 36-byte request the client's belt routine
would send - the potion's id and place, the potions above it in the belt sliding down (the server works them out
again from its own belt and refuses a request that differs: 0x4C7E30), the remove flag the game's ShouldRemoveOnUse
gives (asked through its entry, so Infinite potions keeps the potion), the player or its mercenary as the one who
drinks - and the game does the rest as for a key press (its checks, the potion's effect, the item taken and freed,
the client told). Read: the belt's slots through the game's getter (0x388390, read only), the inventory grid's
items, a running potion's stat list (the lookup the antidote cure already uses; its end frame and its stat), the
Items, CharStats and ItemStatCost rows through the loader, the potions' amounts from the bank's calc code, the game's
frame counter. Written, only at the kill decision of a hit whose total ExecuteEvents added up itself: the killed flag
cleared and life set to what the rejuvenation drunk just before the hit would have left (what exit before death
already writes there). On the UI thread, from the UI pump behind one flag: the game's sound routine (0x1A0780) with
the potion's use sound from its Items row, as the client's belt routine plays it for a key press.

Approved 2026-11-12 for a lethal hit settled at the hit's end, and Cannot be cursed without its curse step (asked
after a user's log, CabbyCodes 1.6.0 with several other plugins: one or more of them hooked FinalizeDamage, the curse
skill step and the item free while the worker was still reading the image - plugins load one after another as it reads -
so "Rejuvenation before a lethal hit" and Exit before death were greyed as "damage routines not hooked", Cannot be
cursed as "curse routine not hooked"; Joshua chose "Both, always" and "Yes, tick only"). No new hook and no new call.
On the server thread, inside the existing ExecuteEvents hook, once the game's own ExecuteEvents has returned (it sets
the record's killed flag there, for life below 1 point or a hit that always kills; FinalizeDamage, which its callers run
next, only acts on that flag: the record), for a hit on the local player whose record has the killed flag: the
rejuvenation against a lethal hit is drunk as approved 2026-11-07 (the same use request, the same choice), and the
killed flag cleared and life set to what it would have left had it been drunk just before the hit; else, under exit
before death, the killed flag cleared, life set to 1 point when below it, and the exit asked. These are the writes the
FinalizeDamage hook made for them; they are made at the end of ExecuteEvents in every game from now on.
FinalizeDamage, where it is ours, stays the last guard (god mode, protected pets, a kill that still arrives there), and
is no longer needed for the rejuvenation or exit before death. Without ExecuteEvents the rejuvenation drinks below its
line only (the tick), the panel says so. Cannot be cursed while the curse skill's step is not ours: the tick ends a
curse on the player with the antidote's cure (at the next server frame), as it already ends one that got on, the panel
noting it under the switch; the Cursed monster modifier's step (approved 2026-09-28 with the other) is hooked on its
own, where until now it went in only with the curse skill's step.

Approved 2026-12-04 for infinite cube ingredients next to other plugins, and identify on pickup the same way (asked
after a user's log, CabbyCodes 1.6.1 with RuffnecKk's Remote Stash: its hook on the item free (0x43EC10, which it
uses only to see a player unit go; every item it passes on) took that entry while the worker was reading the image,
so the cube switch was greyed as "item free not hooked"; yinyin's Cube Output Quantity hooks the product routine
0x5269C0 the same way; Joshua chose "All three calls" and "Yes, move it"). The hooks move from routines' entries to
the game's own call instructions of them, each hook the loader's InstallInlineHook over the five bytes of one `call
rel32`: the transmute's call of the cube's product routine (in the transmute handler 0x4F2490, at 0x4F27BD), the
product routine's call of the item free for an ingredient it used up (0x527D0A) and its Clear Sockets call of the
socket contents' free (0x5270FA); the pick-up routine's call of the item notice (0x471E69), for identify on pickup and
the map's unique, set and rune items, still hooked only while one of those switches is on. The hooks on the entries
of the product routine, the item free, the socket contents' free and the item notice are gone. A call's hook runs the
plugin's code in place of that call (a thunk pushes the call's own return address, so the code is entered as the
callee would be and returns after the call), and that code calls the routine the game called, at its entry, so another
plugin's hook there runs as for the game's own call: the product routine always, the item notice always, the socket
contents' free always (after the socket contents are taken out and kept, as before), the item free for an ingredient
not kept. What is kept, handed back and freed, and the routines that do it, are as approved 2026-09-29 and 2026-10-01;
nothing new is written. Not covered any more: the debug console's transmute (0x412AD0, a second caller of the product
routine), and a plugin that calls the routines from its own code.

Approved 2026-12-05 for presets under D2RLoader 1.4 (asked after a user's log, CabbyCodes 1.6.1 under D2RLoader
1.4.0-beta: Loot filter drops and Extra drops greyed as "the game's item removal not found", and "point spenders
MISSING"; reproduced the same day with 1.4.0 in a folder beside the game, at Joshua's "would it be possible for you to
download the new d2rloader and reproduce it?". 1.4.0 fills the routines it took with int3 and sends every call of
them to its own, the server's handlers of the client's requests among them; the room unlink is now found by the item
expiry's call of it, the routine approved before under 1.3.1 and the loader's own under 1.4.0, which the game's own
calls reach: no new call). Joshua chose "Per-point routines", "Handler's checks too" and "Leave it to the loader". A
preset's points are spent, under every loader, as the server's handlers of the client's requests spend them, and the
game's handlers (0x4B3C70 / 0x4B3EE0) are no longer called. On the server thread inside the tick, as before. An
attribute: the game's routine for one point (0x52DD10 (player, stat)), a point at a time until it refuses or the
preset's number went in; once one went in, the player's items worked out again (0x470C90 (game, player, 0, 0), found
by the reset's call of it: the routine the cube and the requirement test already call). A skill, before each point the
handler's tests in its order, each (player, skill) and read only: the class (0x436BD0), the level and prerequisites
(0x339330), the requirements (0x339C00), and while the player has the skill (0x33DCD0 (player, skill, -1)) its level
without bonuses (0x33D1E0 (player, its skill, 0, 0)) under the most points the skill takes (its Skills row's maxlvl,
read through the loader's tables, 20 for none, as the handler reads it); then the game's routine for one point
(0x438670 (bank, player, skill)); once one went in, the skills worked out again and sent to the client (0x438970
(player)). These are the routines both handlers call, in the same order (D2RLoader 1.4.0's own call them too, read in
D2RCore). The plugin writes nothing itself: the routines write what the handlers' calls of them wrote. A death's wake
under 1.4.0 is left to the loader (the town of the act the player died in); the wake hook stays for a loader that
keeps the game's handler, and the town portals' hooks are as they were.
