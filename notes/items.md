# Items in play, vendors, NPCs and the cube

Consumables, keys, item level, durability, infinite gold, the NPC item services, infinite cube ingredients,
identify on pickup, ignore item requirements.

## Consumables

Consumables: the ShouldRemoveOnUse hook answers false for a TP/ID scroll or a potion under its switch, so the
client's request says "keep" and the server's check agrees; the tome hook skips the quantity update when it is
called from the use effect's site (return address = 0x5817CC + 5, checked to call the routine at install) for the
local player's TP/ID tome. Which item is which comes from the Items rows (loader, game thread, per bank, read by
the tick until the player's bank is classified, every ~5 s; kept for the session): codes tsc/tbk/isc/ibk, potions
by item types hpot/mpot/rpot/spot/apot/wpot (pSpell 3/4/5/6/9 if the types are not found), never quest items.
The classification is cached because the UI thread asks too.

## Auto potions

Auto potions (approved 2026-11-07; asked as "add a new cheat that automatically uses a health potion as needed ... The
user may want to use the potion if their health is less than the value returned by the potion (so none of the potion
is wasted), or ... below a certain % or raw health threshold ... rejuv potions ... maybe should be used before a death
hit lands ... Also we'll need to do all this again for mana potions"; the panel's Cheats section under Exit before
death: Drink healing potions, Drink mana potions, Rejuvenation before a lethal hit, Potions for your mercenary, Also
from the inventory; the TOML's `auto_healing_*`, `auto_mana_*`, `auto_rejuvenation*`, `auto_potions_mercenary*`,
`auto_potions_from_inventory`; the console's `autoheal`, `automana`, `autorejuv`, `automerc`, and a status line). What
the game does decides most of it (the record: potion over time, rejuvenation, ApplyStatRegen, mana regeneration):
- a healing or mana potion's amount (calc1 in 256ths, times the class's HealthPotionPercent or ManaPotionPercent:
  Barbarian 200 / 100, Amazon, Paladin, Assassin 150 / 150, Sorceress, Necromancer, Druid 100 / 200, Warlock
  150 / 200; a mercenary twice) runs over its length (192 / 160 / 171 / 192 / 256 frames for Minor .. Super Healing,
  128 for every mana potion) through one stat list per state; 3.3 doubles it on a roll of vitality (energy for mana);
- a second potion while one runs is pooled with it: the sum over both lengths, so it heals no faster (two of a kind
  at one's rate for twice as long). Joshua chose to count what is still to come, as there is nothing to gain from
  stacking; as first written that counted it toward the line, so a line one potion could not reach drank one a
  server frame until the potions added up (a report of 2026-11-09: the whole belt at once, small potions against a
  high line). From 2026-11-09 none of a kind is drunk while one runs, whatever the trigger, the mercenary's too
  (potions.h wanted; Joshua: "there's no point in drinking an extra potion if it's still filling up"). The same day a
  user on 1.5.1 (that rule in) still had the belt drunk at once, on the Steam build 3.3.94995 (the plugin was made on
  93847): only a stream that does not show where it is read (stream_left) leaves that open, so a drink whose stream
  does not show makes the one who drank wait the potion's own length (the most its stream can run), with a warning
  ("... shows no stream where what is still to come is read: <what the read saw> ...", describe_stream: the state's
  list or none, its end frame against the game's frame, its first stats). Each bank's potions are logged with their
  amounts and lengths (a D2RMM mod may change them; the loader compiles the mod's txt with -txt);
- the regeneration deletes the healing stream the frame life would pass its top, the mana stream once mana is full:
  what was still to come is lost. So "when it fits" (the room left - top less life less what is to come - holds the
  whole of a potion) is the trigger that loses none of it; "below a percent" and "below a number" compare life with
  the line;
- a rejuvenation gives 35 % (Full: 100 %) of the tops of life and mana at once.
Which potion: the biggest whose whole amount fits the room left, else the smallest (potions.h choose). The belt is
looked at in the order its keys reach it; the inventory grid (page 0, stored) only when the belt has none of the kind
and Also from the inventory is on (default). The tick (every server frame, from the life and mana it already reads for
the panel) asks first with the least any row of the kind gives and nothing to come: only when that could want a potion
is the running stream read (the state's stat list: its stat a frame times the frames to its end) and the belt walked;
nothing in reach at the once-a-second count leaves the belt alone until the next. Nothing is drunk in town, while dead
or with an item on the cursor (the game refuses then), and a kind refused waits a second. A rejuvenation's line ("Also
below", 0 lethal hits only) compares life alone (a stream is slow): the smallest that brings life back to the line, else
the biggest. The mercenary (pet type 7, the server's lookup the requirements use): when its life falls below its
line and no stream of its own runs, the biggest healing potion that fits (its amounts twice, no class), with none in
reach a rejuvenation;
looked at the tick after a hit on it (the hit hook marks it) and once a second (poison).
A lethal hit (Joshua chose "as if drunk just before"): a melee hit's life total is in the record before ExecuteEvents
runs, so the hook drinks the smallest rejuvenation whose life (capped at the top) less the hit leaves a whole point,
and the hit then lands on it; none is enough: none is spent, and the hit kills as before or Exit before death stops it.
A hit whose total ExecuteEvents adds up itself (missiles, skills) is settled at the hit's end, in the same hook once
the game's ExecuteEvents has returned (it sets the killed flag there and FinalizeDamage only acts on it: A lethal hit
settled at its end, character-and-combat.md; until 2026-11-12 this was done at FinalizeDamage, which a user's other
plugin had taken): the life the hit landed on (read as it came in, a rejuvenation drunk before a melee hit included),
the same choice, the rejuvenation drunk from the life the hit left, life set to min(top, before + what it brought) less
the hit, and the killed flag cleared. Without the damage hook the switch drinks below its line only: the panel says so
under it ("only below its line: a lethal hit is not met ..."), its slider's 0 reads "off".
When what it brought (a Blood Golem takes a share) is not enough after all, life goes back to what the hit left and the
kill stands. "Always kills" hits are left to Exit before death. The tick's line comes before Exit before death's look;
Exit before death's own threshold in the hit hook leaves at once on a hit below it, before a potion can be drunk.
The drink is the client's use request (potions.h build_request, as its builder 0xED1E0 lays it out: the item, its place,
the remove flag from ShouldRemoveOnUse asked through its entry - infinite potions keeps it -, the potions above it in
the belt sliding down as the client's 0x1C2140 works them out, the player or its mercenary), handed to the server's own
handler (0x4F40C0) on the server thread: the game checks it (the server's 0x4C7E30 refuses moves that are not its own)
and does what a key press makes it do. Whether it was drunk: the potion gone from its place, or (kept) more life, mana
or stream on the one it was for; the item is not read after the request (it may be freed). Checked over the dump with
the game's own code (scratchpad harness reqcheck.cpp, 2026-11-07): the moves and the 36 bytes are the client's for all
65,535 belt layouts and every slot, the server's check takes each request and refuses one with a move missing, and the
inventory and mercenary forms are byte for byte the builder's. The drink sound: a drink hands the potion's use sound
(Items +0x136, when +0x134 is set: 238 item_potion_drink) to the UI pump, which plays it with the game's sound routine
(0x1A0780 (sound, 0, 0, 0, 0)) as the belt routine does for the player; a mercenary's drink plays the same sound (the
belt routine's own for it, the mercenary's voice line 0x5B / 0x5C through 0x106390, is another routine, not approved).
The amounts come from the bank's calc code (data tables +0x228, the Items calc evaluator's own read; a potion's calcs
are single pushes) and the classes' percents from the CharStats rows (+0xC8 / +0xCC) through the loader, read per bank
on the server thread the first time a switch is on (again every 5 s until read). tests/test_potions.cpp holds the
rules and the compiled misc, charstats and itemstatcost rows to their txt; the eight other rows of the potion types
(hpo, mpo, hpf, mpf: pSpell 4 and no stats; the old red and blue potions: pSpell -1, not useable) are left out.

## Keys

Keys: the UseKey hook answers 1 without the original for the local player under the switch when the inventory holds
a key the original would take (the same walk, read field by field, with the game's inventory getter and item-type test,
both derived from UseKey's own calls; the key type 0x29 is read from its `mov edx, 29h`). Otherwise the original runs
("I need a key" with none). Nothing about the key changes, so the client needs no update.

## Item level

Item level: the item-name hook adds the game's string "space" (loader localization `d2r:space`) and "(N)" after the
name the game built, N the item's level (item data +0x38, 1 below that), under the switch, for the rows classified on
the game thread per bank: a code, no quest, ShowLevel 0 (a row with it shows its level already), and a weapon type
(through Equiv1/Equiv2 to weap, but not tpot), an armor type (to armo), or the misc types amul ring scha mcha lcha csch
jewl cjwl (the D2RMM option's rule; the same rows: 291 / 217 / 8 in rotw, 291 / 202 / 6 in the base banks, where the
Warlock's grimoires wa1..waf are untyped and never spawn). The client knows the real level only because the writer patch (checked `0F 85`
then `mov edx, 1`, written with PatchJmpRel32 over the 6 bytes) sends it for every item from the load on, the same
seven bits: switching on mid-game shows right numbers at once, items already in the inventory included. The hook goes
in first, the patch only after it, so nothing changes in what the client is sent unless the name can show it.

## Durability

Durability: the item wear hook and the Impale wear hook return without the original when the owner is the local player
under the switch, so the wear is never rolled (the owner's seed advances a little less than it would). They are the
only routines found that lower durability: stat 72 has no SetUnitStat/AddUnitStat caller, and the two wear routines
write it through 0x2F7940 / 0x43EB30. Nothing is repaired, and nothing changes, so the client needs no update.

## Infinite gold

Infinite gold (approved 2026-09-28): the payment hook answers 1 without the original for the local player under the
switch, so nothing is taken, from the inventory or the stash. Every caller tests the gold itself before (inline, stats
14 and 15), so the price must still be held; the client asks nothing and its gold is the server's.

## NPC item services without their quests

NPC item services without their quests (approved 2026-09-29; asked as Larzuk's sockets, "allowing for infinite
socketing", then all three at Joshua's choice; the panel's Cheats section, `infinite_imbue`, `infinite_sockets`,
`infinite_personalize`, the console's `imbue`, `addsockets`, `personalize`). Charsi's imbue (quest 3, Tools of the
Trade), Larzuk's sockets (35, Siege on Harrogath) and Anya's personalize (38, Betrayal of Harrogath) are a quest's
reward, once. Both sides of the game ask the quest, each its own way:
- the client puts the service in the NPC's menu as the menu opens, when its copy of the quest record has a reward
  to be had (flag 1) for the quest of the NPC's quest row. The menu's opener is hooked, and for the NPC of a
  service that is switched on, once the tick has its quest out of the record (an entry the server would refuse
  is not offered), the row's own routine is called before the original (npcservice::menu_opens). The original
  then builds the menu with the entry. The game takes the entry out again as the next talk begins (it resets the
  menus then), so a switch that went off shows at the next talk;
- the server's handler tests the quest only for an NPC whose record names one. While a service is switched on the
  tick has the quest byte of its NPC's record at 0 (npcservice::on_tick; put back when the switch is off, and by
  hooks::uninstall, after which no tick writes it again; a byte that is not what the game or the plugin left
  there is somebody else's and is left alone, with a warning), so the handler does the service at once: no quest
  test, no first pass with its save, no "reward used". No quest record is read or written: a reward earned and not used is still there afterwards, a
  quest not done can still be done, and no save holds anything of it.
What is done to the item is the handler's own (the record: NPC item service), and so are the game's tests of the
item on both sides. An imbued item is made by CreateItemEx, so the loot switches act on it as on any new item.
At bind (npcservice::bind, after sites::derive): the NPC table and the client's rows are read and each service's
NPC must be in both the same way (npcservice::find, in the header): one record names the service, its class is
the NPC's (154, 511, 512), a quest asks for it, and one row of that class waits for a reward of that quest; the
row's routine must be code of the shape of the game's menu routines. A service that fails any of it stays the
quest's reward (its switch says why); the others work. As a menu opens, before the routine is called, the menu it
writes must be that NPC's (the menus are on the heap, made as the game starts: they are read on the thread that
makes and changes them, and a menu that is another's is left alone, with a warning). sites.cpp reads
the table, the record's size and the fields from the getter and the handler, checks that a record without a
quest goes straight on to the service (the first pass's three ways out come to one place), tells the services
apart by what the handler does for each (the request's flag 0x20 and quality 6; item flag 0x800; item flag
0x1000000), and takes the rows from the opener's walk, whose quest test must be the routine the handler asks with.
Checked without the game (scratchpad harness/, 2026-09-29: the plugin's sites.cpp, npcservice.cpp, mem.cpp and
cheats.cpp over the dump mapped at the game's base, under wine): every signature once, the facts as above, the
three quest bytes out and back in with their switches and nothing else of the table changed, and the game's own
three menu routines run on a menu array of the test's: Larzuk's menu 39 had 4 entries after it, entry 2 the string
0x58DC and the routine 0x10DD30; Charsi's 3 and Anya's 41 likewise; no menus, too few, or another NPC's menu in
the place, and nothing is called.

## Infinite cube ingredients

Infinite cube ingredients (approved 2026-09-29; asked as "items will no longer be consumed when creating the new
item. Since the items were in the cube at the time of the recipe, place them back into the player's inventory, or
drop onto the ground if no space permits it"; Joshua chose "ingredients + sockets": Clear Sockets gives back what was
in the sockets too; the panel's Cheats section, `infinite_cube_ingredients`, the console's `cube`). A transmute's
second pass (after its first has saved the characters) runs the product routine, which takes every item out of the
cube, makes the products, then frees each ingredient it used up, and for Clear Sockets (3.3's cubemain has
useitem,uns) frees what was in the sockets of the item it empties:
- the hook on the transmute's call of the product routine (0x4F27BD) marks the transmute (a thread-local) for the
  local player under the switch and calls the routine at its entry. Inside it the hook on the routine's call of the
  item free for an ingredient it used up (0x527D0A) keeps the ingredient instead of freeing it, and the hook on its
  Clear Sockets call of the socket contents' free (0x5270FA) first takes them out the way the routine's own other
  branch ("rem", which 3.3's data never uses) takes them out and keeps them; the game's free then finds the sockets
  empty. Every other free runs as the game has it, through no hook of the plugin's (until 2026-12-04 the routines
  themselves were hooked: see The calls, not the routines, below);
- when the routine is through, each kept item goes back, the ingredients in the cube's order and then the socket
  contents: into the inventory the way the quest reward giver hands a player an item (a free spot of page 0, the
  inventory's move, the client told as the cube tells it of its products, flags 0 and command 2, what the player's
  items give worked out again for a charm that counts there), else at the player's feet as the giver drops one,
  else (no spot on the ground either; a warning) freed as the game would have. The client, told a moment before
  that the item was gone (command 4), is told it was added: the pair the product routine sends for an ingredient it
  changes in place.
An item a recipe changes in place (useitem: an upgrade, added sockets, a repair, Clear Sockets' item) is its product
and stays in the cube, changed: nothing is copied. Every item that comes back is the unit the game had (its id, its
seeds, all of it), so nothing a save keeps disagrees with it. The portal recipes (the Cow Level, Pandemonium, the red
portal) keep their ingredients too: the game's routine opens the portal, or answers 0 and then nothing is used up in
the game either. The quest recipes (the Horadric Staff, Khalim's Will) give their parts back beside the quest item,
whose event runs as always. A product that does not fit in the cube is freed as the game frees it (with every
ingredient out first, the room is the game's own). sites.cpp reads every routine it calls from the giver's code and
checks that the product routine tells the client with the giver's notice and frees with the item free it names, that
the giver's free is that one, its inventory getter the key use's and its room getter the one found by name, that the
socket contents' free asks the same inventory getter, and that the routine's own "rem" branch calls the giver's
setters. Checked without the game (scratchpad harness/, 2026-09-29: the plugin's sites.cpp and mem.cpp over the dump
mapped at the game's base): every signature once, each routine and return address where the record has it, the
other facts derived as before. Until the evening of 2026-09-29 the socket contents' free was all the same never
hooked in the game ("hooks: socket contents free not resolved - not hooked", and Clear Sockets' socket contents
destroyed as in the game): its signature is the whole routine, 88 bytes, and the hook installer's buffer for the
expected bytes had 80 (the harness had asked with a buffer of its own). The buffer has 128 now; of the hooked
routines no other has a signature above 80 (78 the longest).

The calls, not the routines (2026-12-04). A customer's 1.6.1 log, next to RuffnecKk's Remote Stash: Infinite cube
ingredients greyed out ("item free not hooked"), the item free's entry already a jump to
d2rl-ruffneckk-remote-stash.dll+0xAF90 (the loader takes one hook a routine). yinyin's Cube Output Quantity hooks the
product routine's entry the same way. Those routines are the game's, called from everywhere (the item free has 47
callers), and any plugin may want them; the three places the switch acts are the plugin's alone. So the hooks are on
the three call instructions (approved 2026-12-04, "All three calls"): the transmute's call of the product routine, and
the routine's calls of the item free and the socket contents' free; each through the loader's InstallInlineHook over
the call's five bytes (a `call rel32`, still aimed at the routine when it goes in), with a thunk as the detour
(callsite.h: the call's return address pushed, so the impl is entered as the routine would have been, and a stack walk
goes from it into the game) and no trampoline kept: the impl calls the routine at its entry, so another plugin's hook
there (Remote Stash's, Cube Output Quantity's) runs as for the game's own call. No return address is read any more.
sites.cpp finds the transmute's call by signature (its seed 0x4F27BD) and checks that it calls the product routine, and
the routine's two calls as before. Not covered any more: the debug console's transmute (0x412AD0), and a plugin that
calls the product routine from its own code. Checked without the game (scratchpad harness/, 2026-12-04: the plugin's
sites.cpp, mem.cpp and callsite.h over the dump, MinHook for the loader's hooks): with stand-in hooks on the item
free, the socket contents' free, the product routine and the item notice put in before the image is read, between the
read and the derive, or after both, the facts were derived alike; the call hooks went in, and the game's own code run
through each (0x527D04 -> 0x527D1B, 0x5270EA -> 0x5270FF, 0x4F27AF -> 0x4F27C4, 0x471E3D -> 0x471E6E) entered its
impl as the routine (rsp 8 mod 16, the return address the call's), with the arguments the game set (the notice's
nine, five of them on the stack), went on after the call with the stack balanced and the callee-saved registers kept,
and reached the stand-in at the routine's entry; a kept ingredient made no call of the item free.

## Identify on pickup

Identify on pickup (approved 2026-10-01; asked as "add a new cheat to automatically identify items on pickup"; Joshua
chose the notice hook, and pick-ups only; the panel's Cheats section under Infinite identify, `auto_identify`, the
console's `autoid`). Every item picked up from the ground goes through one routine (the record: item pick-up): a
click on an item (the request 0x16), the pick-up straight into the Horadric Cube (0x5F), Telekinesis, four console
commands. It takes the item off the ground and puts it in the inventory grid, the belt or the cube, or on the cursor
when the request asks for it, with the inventory's own move, and its last call is the item notice, which sends the
item's packet to the clients (the whole item, through D2RCore's SerializeItem: its properties only once it is
identified). Gold and a stack the item merges into never come to that call.
- the pick-up routine's call of the item notice (0x471E69) is hooked, not the notice, which the hook calls at its entry
  (from 2026-12-04; until then the notice was hooked and acted only on the call whose return address was the
  pick-up's, 0x471E6E): the notice has 124 callers, D2RCore's among them, other plugins may hook it, and Reimagined's
  Gem Bag UI refuses to act while its bytes are not the game's (see Infinite cube ingredients: The calls, not the
  routines);
- for the pick-up's call, under the switch, for the local player and an item without the identified flag (the one the
  identify routine tests, read from its code), the identify routine is called with the argument an Identify scroll
  and Cain pass (1): the flag, a charm's stats counted where they count, the clients told, unit event 6, and a drop's
  unique or set item recorded in the Chronicle (every player's of the game: offline the local one's);
- the identify routine's own update reaches the client for an item that is stored, worn or in the belt, and not for
  one on the cursor (the packet sender sends nothing in that mode). So an item the pick-up put on the cursor is
  identified before the pick-up's notice, whose packet then carries it identified; any other after it, the way the
  quest reward giver identifies an item it has just told the client of. Before the pick-up's packet the update would
  be one of an item the client still has on the ground.
What is written is what identifying writes, by the game's own routine. A pick-up never puts an unidentified item on
the body (its test asks the identified flag first), so a magic quiver goes to the inventory as in the game, identified
there. Items already carried or stashed stay as they are (Joshua's choice: no sweep of the inventory). sites.cpp finds
the three routines by signature, checks that the pick-up's last call and the identify routine's notice call the item
notice (and that the quest reward giver's notice, read for the cube, is that one too), and reads the flag; when, by
the item's mode, is autoid.h's (tests/test_autoid.cpp). Checked without the game (scratchpad harness/, 2026-10-01:
the plugin's sites.cpp and mem.cpp over the dump mapped at the game's base): 105 of 106 sites usable (the unit lookup
has its two copies), the three once each, the notice's return 0x471E6E, the flag 0x10.

## Ignore item requirements

Ignore item requirements (approved 2026-10-03; asked as "add a new cheat to ignore requirements from items so that a
level 1 with no stats could use anything"; Joshua chose the hook with a refresh at a switch over the hook alone,
class-only items kept with their class, and the mercenary too, under its own switch; the panel's Cheats section after
Infinite cube ingredients, `ignore_requirements` / `ignore_requirements_mercenary`, the console's `requirements` /
`mercrequirements`). What the game does (the record: item requirement test): every test of whether a unit can use an
item, on either side and D2RCore's, asks one routine, which asks level, strength and dexterity first and then the
identified flag, a tome's quantity, the restricted sockets and the class.
- the routine is hooked (any thread). With both switches off it is the game's, flags and all. For the local player
  (game::is_local_player: the server's unit or the client's copy), or its mercenary (the mercenary flag, and the AI
  record's owner on the server or the client's pet list's mercenary of the local player on the client), under that
  unit's switch, the original is called with flags of the hook's own, and then the three flags it hands back say met
  and a no is the routine's later tests asked again the way it asks them (requirements.h: answer, restricted,
  class_ok): the identified flag, the tome's quantity, the restricted-socket test itself, the class against the item
  type's ItemTypes row and, for a hireling, its Hireling row. A no with all three met was a later test's and stays.
  The rows are read where the game's getters read them (the data tables' array), on whatever thread asks, as the
  original has just read them;
- so the client puts the item on, the server's inventory move lets it stay, the server's refresh counts what it gives
  (a charm's too, through D2RCore's IsCharmUsable), a tooltip's requirement lines are not red (the tooltip builders
  color them by the flags), and the inventory's background is not red;
- when a switch changes in a game, the tick (server thread) calls the cube's refresh (0x470C90) on that unit: the
  game takes every worn item's stats off and puts back those the test passes, so what is worn counts, or stops, at
  once (a dead character's once it is alive again; the mercenary only while it is with you, found by 0x4FF1A0 with
  pet type 7, and else as it comes back, when the game works its items out itself). A game's load works them out by
  itself, so the first tick of a game only takes the switches as they are;
- switched off, the game's own rule is back: what is worn stays on, and an item whose requirements are not met
  gives nothing (red). Nothing reaches a save but what the game itself writes.
Class-only items stay with their class: the game's data has hand-to-hand animations (cof files `..ht1` / `..ht2`) for
the Assassin alone, so a claw on another class would have none, and how another class's items look on a character is
something the game never shows (Joshua's choice, asked with the hook). sites.cpp finds the routine, the client's
mercenary check and the server's pet lookup by signature (each once), reads the tail's three places of the routine
(each refusal a jump to the same `xor eax, eax`), the getters' tables and layouts, the client's pet list from the
lookup the mercenary check calls, and checks that the cube's refresh asks the test; without the routine's tail as
read both switches are greyed, without the mercenary's parts its switch alone. Checked without the game (scratchpad
harness2/, 2026-10-03): the game's own routine run from the dump mapped at the game's base, with MinHook on its entry
(as the loader hooks it) and requirements::test as the detour, over data tables made from the loader's compiled rows
(weapons, armor and misc as the Items rows, ItemTypes, Hireling), its four D2RCore entries stubs (a unit's stats, the
item's requirement percent twice, the level requirement), a client pet list of the test's: 692 items x 40 units
(players of each class, yours and another's; mercenaries of each hireling class and a monster that is none, the
server's of yours, the client's copy, another's; a summon of yours) x identified or not x equipping x three body
locations x two tome quantities x each switch: 1,992,960 cases, none off. With the switches off, the game's answer
and flags; for your units under their switch, the game's own answer with level, strength and dexterity far above
any requirement, and the flags met; for every other unit, the game's (124,356 answers turned to yes, 171,804 kept no
by a later test). tests/test_requirements.cpp holds the rule, and the compiled ItemTypes and Hireling rows to their
txt (the class and body locations; the version, monster class, act and equivalentcharclass) and pettype.txt's row 7
to "hireable".
