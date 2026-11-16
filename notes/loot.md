# Loot: drops and the item generator

The loot switches' notes: the drop sessions, the loot filter and the Chronicle, the picks, perfect rolls and
the affix switches. The seeds an item is made from are in `notes/item-seeds.md`; the routines named here are in
the record (`notes/re-record.md`), the switches' checklist items in `notes/test-checklist.md`.

## Loot

Loot: the TC drop core hook runs a session for monster drops (no array) and object drops (their array), not
for the drop test commands (a monster with an array). With the loot filter switch the first pass skips NoDrop;
the items it made (our 6-slot array for monsters) are tested with the game's IsShown after the pass (gold find is
applied by then), hidden ones taken off the ground with the expiry sequence (a unique's dropped bit cleared
first) and their slots nulled; then passes with skipNoDrop refill (quest items from a refill are removed, never
duplicated) until done, 200 items in a row without a keeper (a champion, unique, boss or Herald 300, and 900
while its drop has nothing to show yet), 64 passes in a row that make nothing, 300 + 100 per wanted item tried, or
30 ms (the log's own time left out: a line takes the loader some 5 ms). A pass goes through the TC's picks in
their order and stops at its outMax, and a unique's TC is its item and then four potions (Unique: picks -4, Uitem
x1, Cpot x2 with 2 picks each; a champion's Citem and two potions), so under a filter that hides potions a pass's
outMax is how far into a pass a keeper has come yet (1 with none), and every 8th pass takes the whole TC again.
Nothing is filtered while a `LootFilter*` panel is open (PanelManager messages). Superior/ethereal/
socketed: after the quality step, unless restore or quest: request quality 1/2 -> 3 and the returned 1/2 -> 3, request
flags |= 4 (ethereal) and |= 0x10 (socketed; off unless the socket roll's flag test is found); the generator's own
rules decide the rest (the socket roll still checks the base and "no sockets", and its count is untouched: only the
33 % chance is skipped). Perfect rolls: the roll hook always calls the game first
(seed stream unchanged) and answers max(a, b) for items when the return address is in .text and not a choice
site (all eight must resolve and call the roll, else the switch stays off: which skill, class, stat or property group
entry, and a group entry's param, such as Wraithstep's skill tab). An armor's base defense is rolled by
the unit's seed, the one a save keeps, so it is not written: the item is made from a unit seed that rolls the top
(see Item seeds). Items rows come from the loader's DataTableService (row 0x1C0: +0xD4 minac, +0xD8 maxac, +0x121
durability, +0x12E / +0x130 type / type2, +0x13A quest) on the game thread.

## Extra drops for elites only

Extra drops for elites only (asked 2026-09-28; the panel's switch under the count, `extra_drops_elites_only`): a
session adds the extra drops only for a source that tends to drop better: a monster whose kind (monster data +0x1A)
has champion, unique, super unique or Herald (0x20E) and neither minion bit, or a boss: the MonStats boss flag on a
row with Rarity 0, which leaves the Putrid Defilers out (the row through the loader's getRow on the game thread,
0x1FC bytes checked; findRowById does not take MonStats). A unique's minions (0x10) and a Herald's (0x400) are
ordinary: they drop from the base TC, and 3.3 gives a Herald's tier a TC level boost (0 / 3 / 6 / 9 / 12, RotW Hell
only) and its minions none. Objects (chests, barrels, urns, bodies, racks) get none. Nothing new is called or
hooked: the kind is read from the source the drop core hook is handed. The kind is worked out for every monster's
session (the longer search goes by it too), named narrowest first because a champion has the unique bit as well
(0xD) and a super unique both of its own. The first four sources passed over and the first four elite sessions are
logged with the kind bits (every one with `trace`).

## Why a unique dropped nothing

Why a unique dropped nothing (Joshua's run, 2026-09-28: loot filter on, 20 extra drops, elites only, the grail
filter "Cabby Warlock": hide everything; show gold, five bases, and the unique and set items of the codes still
missing): "monster 311 (unique) drop: 5 dropped, 5 hidden by the loot filter, 20 extra asked; 0 added in 40
passes, 25 omitted", while four champions got 22 each. The patience was counted in items, 200 in a row: 40 passes
of a unique's five, four of them potions, so 40 real rolls; a champion's item pick is gold 84 times in 133, which
the filter shows, and a unique's has none. A model of the TC walk, the quality ratios and the once-a-game uniques
over the txt files (scratchpad sim/, rough): one roll of a unique's item in about 100 is a keeper under that
filter (MF 300; 1 in 250 without), so a unique came out empty two times in three from a game's first kill on,
and showed 0.5 items a kill; with the search above 4 to 7 items, empty in 0 to 3 % (8 % without MF), about 1,000
items tried a kill. The uniques run out over a game (each drops once: 188 on that list at level 96), sets do not.

## The loot filter asked first

The loot filter asked first (Joshua's idea, 2026-09-28: take what the filter hides out before the roll rather than
roll thousands of times). A drop is refused before it is made, not after: the drop core makes every item through
0x444680 -> CreateItemEx, which is hooked already (the unit seed), and takes "no item" from it as it does when
there is no room. Inside a filtering session (the first pass too) the hook asks loot::refuse: a request of the
session's (its source, mode 3, no restore, version >= 100, a quality 1..7) is refused when the filter hides the
class at every quality the asked one may become: itself, rare for a unique, and magic, superior, normal and low
(the generator's fallbacks and "must be" rules; an item that must be unique, Items +0x139, gold and quest items
are never refused). What the filter says of a class is asked of the game's own IsShown with a stand-in item in the
plugin's memory (game::loot_filter_would_show: unit type 4, class, bank, data -> quality and the ethereal flag),
16 answers a class, kept until the filter may have changed (a LootFilter panel opened or closed, a game left).
No game memory is written, no new routine is called or hooked. The treasure class is still walked and the quality
still rolled by the game, so what drops is the game's own distribution under the filter, as before: only the
making and taking away is saved (and the removal notices, one 0x0A packet an item). Checks: every item a session
does make is put to the game's test, which must say what the stand-in said of its class, quality and
ethereal-or-socketed, and its quality must be one the asked quality may become; one refusable drop in 32 (in
1,024 after 128 of a filter's answers held) is made all the same and must be one the filter hides; nothing is
refused before an item has been seen to come from the bank the answers are asked of (Game +0x106). Three answers
that do not hold turn it off for the session ("asking the loot filter first is off"), and drops are made and
then shown to the filter as before. The model (sim/sessions3.py, no time limit in it): a unique shows 15 items
at a game's start and 5 by its 20th unique (MF 300; the list's uniques run out), 2.4 to 3.7 without MF, empty in
0 to 8 %, in 4,000 to 7,500 rolls a kill (the most 14,000) with some 10 items made besides the checks (about 800
made before). What a roll that ends in a refusal costs in the game is not measured yet: the session lines say.

## Drops picked among what the filter shows

Drops picked among what the filter shows (asked 2026-09-28: "the rolls are only on possibly dropped items including
the ranges of effects they could have, so that we only roll within allowable items instead of having to ever do
rerolls; we should only refuse drops if that creature no longer has any means of dropping an item within the loot
filter list"). dropodds.cpp works out what a treasure class drops instead of rolling for it:
- The leaves: every item entry the walk can come to, with the mods on the way (the greater at each level) and how
  many of it one walk makes (a pick's share of the chances times the picks; picks below 0 by their order; NoDrop
  skipped, as the switch has the drop core walk it). Treasure classes that drop the same for every source are kept
  flattened; an entry with a condition is taken when the drop core says so.
- The qualities: per leaf the quality roll's chances from its ItemRatio row, the item level, the killer's magic find
  and the mods; 7 or 5 for an entry that names a row; the caller's quality when it gave one.
- The forms: what the generator makes of the quality asked (what the item must be; all superior; a set item only
  with a row at the item's level; a unique by the share of the base's rows, by rarity, that have not come yet, and
  rare or magic for the rest), each with the chances of ethereal (5 in 100, the treasure class's chance, all
  ethereal) and sockets (33 in 100, ..., all socketed) where the base and quality can have them.
- The filter: its 16 answers a class (quality x ethereal-or-socketed, the stand-in of the loot filter asked first).
  A form it shows is kept with weight leaves x quality x form; gold is kept as shown until a pile is hidden.
The game's own walk still runs first, once (it decides how many items drop, makes quest items and gold, and takes
the entries with conditions as it does): the item creation hook judges each request by its forms (dropodds::judge).
All shown: made as it comes. Some: by their chance one of them is made, else none. None: not made (one in 32, later
in 1,024, is made all the same as a check). A form is said through the request: the file index +0x50 (a unique row
still to come, picked by rarity; or one that came already, which has the unique step fail as it does when it comes
to such a one itself: a rare with three times the durability) and the flags +0xC0 (4 / 2 ethereal for sure / never,
0x10 / 8 sockets / none); the request gets its own back after. Every pick that came to nothing, and every extra
drop, is then one pick among the plan's outcomes, made by the drop core from a treasure class of the plugin's own:
a copy of the game's record with one entry (the leaf's own, from the game's memory), one pick (picks -1, so nothing
is rolled for it), no NoDrop, the leaf's mods, no condition; the quality is the drop core's argument (0 for a leaf
shown in every form: the game rolls). So each drop is one weighted pick and one item made; no roll can miss. A
unique made is weighed out of its base at once. What only the game can say is asked of the drop core the same way,
with the hook refusing the item it then asks for (an item asked for is a yes; picks -1 and a quality given, so no
roll): whether there is room beside the source (the request also says the level the source's items get and its set
29 flag), whether a treasure class's condition holds (its record's condition fields, flag 0x40), an item entry's
(flag 0x80 and the entry), a unique row's calc (flags2 4). A session asks once per treasure class or calc.
No new hook and no new routine: the drop core's original and CreateItemEx's hook, as before. New in kind: the drop
core walks records that are the plugin's, and the hook writes two fields of the request (on the game thread,
inside the hook). Checks: every item made is put to the game's filter test (a verdict that differs counts as a
mismatch, three turn the asking off); an item made in a form said must have that quality and those flags, else the
outcome is not picked again in the session and counted ("came out otherwise"); more than one in eight after 32
turns the picking off for the session and the search below takes over. The plan is not used in a classic game
(bank 1), before an item has been seen to come from the game's bank (a run's first drop: its own walk is judged by
what a quality may become, its picks are the plan's), when a table's rows have another size, or for a treasure
class that keeps a NoDrop: the search then runs as before. Cost (tests, tables of the game's size):
2.4 ms the first time in a game (the bases read), 0.05 ms a session after, under a microsecond a pick; the filter's
answers for a treasure class's 400 classes are asked at its first session after the filter changed.
`cabbycodes dropcheck [walks]` (5000): at the next monster's drop the game walks its treasure class that often with
the hook refusing every item and counting the class and quality asked for; the counts are set against
dropodds::expected (totals, by quality, the kind furthest off in roots of its count): "the odds worked out are the
drop core's", or a warning. tests/test_dropodds.cpp: the quality roll and the walk as the game has them against
the chances (400,000 rolls, 300,000 walks a case), and a small game (items, uniques that came, set items, treasure
classes with mods and conditions, three filters, the loot switches) in which rolling everything and throwing away
what the filter hides, the game's walk with the hook's judge, and the picks give the same drops.

## A latent sunder charm from a monster that is no Herald

A latent sunder charm from a monster that is no Herald (Joshua's run, 2026-09-28, one within minutes) is the
game's own rule, not a pick past a condition. The six are UniqueItems rows 426 and 428..432 ("PreCrafted ..."):
code cm3 (the grand charm), picked among (flags 1), rarity 1 each, level 75, DropConditionCalc
cond('Difficulty', hell); the base's other one is Gheed's Fortune (row 359, rarity 15, level 70), and 2.5's six
(rows 401..406) are not picked among. So the unique step makes a grand charm that comes out unique in Hell at item
level 75 or more one of them 6 times in 21. The treasure class 'Sunder Charms' (cond('MonsterTestElite', herald))
names the same rows and is an entry of the Heralds' treasure classes only ('Act N (H) Herald Item X', 'Herald
Charm 9 / 10'): no other monster's treasure class leads to it (followed over the txt), so a Herald has that
class's odds and every monster the grand charm's. The plain game: a unique monster's item is a unique grand charm
once in 8,400 kills (magic find 300, item level 98: a walk makes 0.0033 grand charms, 3.6 % of them unique), a
latent charm once in 29,000. Under the grail filter with 20 extra drops a pick is one of the few things shown
(0.0083 of a walk), so 1.4 % of the picks are unique grand charms: a latent charm about every tenth unique
monster, until the six have come (each once a game). The first run of the picks (the log of 2026-09-28 20:31):
"25 picked among what the filter shows of treasure class 'Act 5 (H) Unique C Desecrated' (587 items in 177 forms
it shows; a walk makes 5.02 items, 0.0083 of them shown), 0 came out otherwise, 8 questions to the drop core,
2.0 ms; 0 omitted", no warning.

## The search

The search (until 2026-09-28 the only way, now what runs when the plan cannot be made): the treasure class is
walked again until something the filter shows comes out, with the patience below; the hook refuses a request whose
class the filter hides at every quality the asked one may become.

## Chronicle drops

Chronicle drops (asked 2026-09-30: "add a new option for the loot window to make possible drops based off the
missing chronicle items. If used with the loot filter option at the same time, then they act as an AND so drops
from either can happen"; the panel's Loot section, `chronicle_only`, the console's `chronicle`). The Chronicle is
3.3's record of the uniques, set items and runewords found (the record: Chronicle ...): the game's lists of the
entries there are, and the player's maps of those found, filled from the shared stash and by identifying a drop.
The switch works as the loot filter switch does, with "a unique or set item of a row the Chronicle misses" in place
of "what the filter shows", and with both on a drop is kept when either holds:
- chronicle.cpp reads, at every drop session (and every 5 s from the tick for the panel's counts, while the switch
  is on), the game's two lists (rebuilt only when their buffers change; their counts must be the totals the game
  divides by) and the local player's two maps (walked bucket by bucket, not hashed). What it misses is the entries
  less the ids found, less the rows kept as drops in this game: a unique drops once a game by the game's own rule,
  and a set item is taken out the same way here, so twenty extra drops are not twenty of one set piece (a new game
  has it again until it is identified). Nothing is written; the offsets and the lists come from the three routines'
  code (sites.cpp).
- dropodds.h: the request has the missing rows (`uniques`, `sets`) and whether the filter's answers count
  (`filter`). A form of a unique still to come is split by the rows: the part whose row is missing is kept whatever
  the filter says of it, named to the unique step from those rows by rarity (pool kUniqueWanted); a set item's path
  likewise, its rows by the set step's own candidates and rarities (0x58ACD0, a named row taken as it is), named
  from the missing ones (kSetWanted). What the filter shows keeps its forms as before; the Chronicle's are added
  only for the ethereal and socketed states the filter hides, so nothing is counted twice. Gold only the filter
  wants (with it off the judge refuses gold, the plan leaves it out); quest items come as always. A form that names
  a row carries it (Force::row), and the item made must be that row.
- loot.cpp: a session asks the filter only with its switch on and its editor closed (with the editor open nothing is
  filtered, the Chronicle's part neither), the Chronicle only in an expansion game when it could be read. Every
  test of a real drop is "shown by the filter or missing from the Chronicle" (quest items kept in the first pass);
  a kept unique or set item is taken out of the missing rows before the plan weighs its class again. The search's
  refusal goes by the filter's answers for what a quality may become and, for the Chronicle, whether the base has a
  missing unique (asked quality 7) or set item (5) at all (dropodds::may_be_wanted). The checks are the filter's
  as before, plus: an audited drop that the Chronicle misses, and a named row that came out otherwise, count as
  mismatches and misses. A drop the judge refuses by the chance of its forms (some are wanted, the roll said no:
  dropodds::Answer::kNotThisTime) is no longer one of the drops audited: made as it comes it may well be wanted, and
  it used to count as a mismatch (with the filter alone only where a unique's rare stand-in is hidden and some of
  its base's uniques came; under the Chronicle at nearly every unique or set item request).
No new hook and no new routine: the drop core's and CreateItemEx's hooks as before; the request's file index is
written for a set item's row as it is for a unique's. Runewords are left out (made, not dropped). Checked without
the game: tests/test_dropodds.cpp's small game with a Chronicle (the rows it misses among uniques that are picked
among, above the item's level, named only, with a condition, that must be unique, that come any number of times,
and a set item beside one a treasure class names), alone and with a filter, all loot switches: rolling everything
and keeping what either wants, the judge on the game's walk and the picks agree within 3.1 sigma; a set item that
came leaves the plan. tests/test_chronicle.cpp builds a map as the game's insert does and reads it back, and refuses
what is no such map. The plugin's sites.cpp over the dump (a scratchpad harness): the three sites once each, the
Chronicle at player data +0x220, the uniques' map +0x20 (sets' +0), buckets +8 and their count +0, an entry's next
+0 and id +8, the lists 0x2A9BDB0 / 0x2A9BDC8 and their counts and totals where the record has them (the dump's
lists are empty: it is taken before the tables are read).

## Perfect rolls' class item skills

Perfect rolls' class item skills (approved 2026-09-27): the class skill step's bonus argument (the one the request's
flag 0x20 fills with the item level) is raised to the least bonus that clears both its thresholds on a roll of 0,
max(count threshold + 1, 2 x level threshold) = 180, read from its code: three lines, each +3; which skills stays
its pick. (The game's own imbue gives the step a bonus too, the item level: three lines for sure, +3 on a roll of 41
and up.)

## A superior item's kind

A superior item's kind (approved 2026-09-29; asked as "I don't think superior items are always rolling with max
stats added to them"). Perfect rolls put every value of a superior item at its top (the saved ones read 15 / 15 / 3),
but which bonuses it has is a pick: the superior step rolls one of the QualityItems rows, inline on the item's seed,
and takes the first that goes on the item (the record: superior step). So an armor came with durability alone one
time in three, and half the weapons without enhanced damage (the collection's Monarch and Dusk Shroud runewords on
Xeen: kind 4). The step's test of a kind is hooked (its one caller is the step):
- the quality step's hook, which the generator runs before every step of an item's (the fallbacks run it again),
  marks the item on its thread;
- at the step's first question for a fresh item (no restore, quest or display item) under perfect rolls, the hook has
  the test's original say of every kind the step picks among whether it goes on the item (how many it picks among
  as the step counts them: the few for a base that is thrown or has no durability, from the Items and ItemTypes rows
  through the loader), and works out the best of those that do (superior.h: a bonus counts 4 for enhanced damage
  or defense, 2 for attack rating, 1 for anything else, times its top against the most any kind that fits gives of
  it; the bottoms decide between equal sums, and between kinds equal in both the step's roll does);
- from then on it answers no for every other kind: the step marks them tried and rolls again until it comes to the
  best one, which it makes itself (the file index, the mods, the class skills).
So an armor has enhanced defense with durability (kind 7) and a weapon enhanced damage with attack rating (kind 3;
Joshua's choice, no kind has all three), at 15 / 15 and 15 / 3 by the property roll's hook. A weapon too weak for
a percentage to show (a wand, a dagger) gets the game's "+1 to Maximum Damage" for its enhanced damage, as always.
Nothing is written, and nothing of the game's is called but the hooked test's own original. The item is one the
game makes whenever its roll comes to that kind first; the item's seed stream goes on from another place than the
game's would (as with max affixes), which no save keeps. Checks: a row the step asks of that is not one of the
kinds looked at leaves that item to the game (the loader's rows are taken to be the game's own; a row handed over
from elsewhere is known by what it holds); every item whose step was told no must come out superior and of the
kind it was told to take (the item creation hook asks), and the third that does not turns it off for the session
("a superior item's kind is the game's pick for the rest of the session"). sites.cpp finds the step and the test by
signature, reads the step's small count and the two fields from the step's code and the thrown test's, and checks
that the step's call is the test.
Checked without the game (scratchpad harness2/, 2026-09-29): the game's own step, test, item type test and table
getters run from the dump mapped at the game's base, over data tables made from the loader's compiled rows, with
the plugin's loot.cpp, sites.cpp and mem.cpp (stubbed: the log, the switches, the loader's table service, and the
two routines the step calls with its kind, the apply of its mods and the class skills). Over every weapon and armor
base with 48 seeds each (25,104 items): switched off, the kind is the one a second implementation of the step
rolls; switched on, every weapon has kind 3 and every armor kind 7 (the nine quest bases the game's pick), with the
test asked 4.2 times an item instead of 1.7, under a microsecond an item; the same with the loader's rows a copy of
the game's; a restore, a display item and a step without its quality step get the game's pick; three items made to
come out otherwise turn it off.

## Max affixes

Max affixes (approved 2026-09-27): the magic, rare (expansion) and crafted steps are hooked. Each runs as the game
made it; then, unless the request is a restore (+0x3C), the item a quest item or a display item, the item is topped
up: magic, the missing side (unless the request's id for it is -1); rare, the step's loop carried on to its table's
top (6; a jewel, the type its `cmp eax, 3Ah` names, to its base + 1 = 4); crafted (expansion items only: the classic
picker leaves groups to its callers), to its top minimum (4). Each added affix: a coin for the side (the plugin's
own, not the item's seed), at most 3 a side, the picker with must and apply (its properties applied at once, through
the property roll, so perfect rolls apply), the request's forced id for that side's next affix, the id in the side's
first empty slot; a side the picker finds nothing for is closed. The top-up comes after the step's own mods and
0x58A050's class skills, so the item's seed stream afterwards is not the game's (the ethereal and socket rolls that
follow in 0x442D60 still roll). sites.cpp derives the picker and the setters from the magic step's calls, checks the
rare and crafted steps call the same picker and walk the same request fields, and reads the counts' tops and the
slot offsets from their code.

## Best affixes

Best affixes (approved 2026-09-27, within the item's own level): the picker wrapper 0x58AE00 is hooked, and the rare
step's two direct calls of D2RCore's picker are pointed at it (`PatchCallRel32`; the wrapper hands an expansion item
the same arguments and group 0). The three step hooks mark the item they make (thread-local) when the switch is on
and the item is fresh (not a restore, quest or display item) and not classic (version 0: the classic picker's rules
differ). The picker hook acts only for that item, and never on a forced id: it calls the original with apply 0 (the
pick and the seed stream stay the game's), keeps the best row of the pick's family, and applies the kept row itself
(0x3D3670) when the call asked for it (the magic step, max affixes' additions; the rare and crafted steps apply from
the slots after their loops). A family: the rows of the pick's side (the table's starts), group and classspecific
whose properties give the same stats: per mod, each Properties slot's stat (a stat-less function such as dmg% by its
function), its val, and the param when it names a skill or tab (not for functions 14..17, where it is an amount).
So swing1/2/3 (IAS), move1..3, balance1..3 and cast1..3 are one family each, and dmg-cold goes with cold-min/max/len,
while ac, ac% and ac/lvl (one prefix group) stay apart. Candidates: the rows the picker could have picked for the
item: spawnable (when asked), version, the level window against the item's affix level (the picker's formula from
Items +0x10D and +0x150), rare-only for qualities 6/8/9, frequency, and 0x3D4220. Best: the sum over the family's
stats of the row's top / the family's top for that stat, then the same for the bottoms; a tie keeps the game's pick.
Magnitudes, so "ease" (-requirements) counts as more the lower it goes. By value, not by level: a circlet takes both
the amulet table (the Whale 81-100, level 50) and the ring/helm table (the Mammoth 31-40, level 68). A Python port of
this over the loader's compiled rows (2026-09-27): amulet life at alvl 12 / 30 / 60 -> Fox / Colosuss / Whale, circlet
life -> Whale, large charm life -> Vita 41-45 (the level-110 46-50 row never spawns), MF: amulet, boots, circlet Luck,
ring Fortune, rare boots Fortune (Luck is not rare), small charm Good Luck; IAS: weapon Quickness (Alacrity at alvl
30), gloves Alacrity; FRW boots Acceleration; FCR orb and circlet Magus, amulet Apprentice (its only one); armor
Godly, weapon Cruel. Not covered: forced picks.
The automatic affix (approved 2026-09-30; asked as "the perfect rolls paired with best affixes cheats didn't produce a
sacred targe with +45 all res, instead giving me 30 all res"). A base whose Items row names an AutoMagic group (+0x100)
gets one automatic affix, the generator's last pick (qualities 1, 2, 3, 4, 6, 8, 9), through the picker's twin
0x58AE80: 3.3's groups are 300 and 302 the Amazon bows and spears (+1 .. +3 to a skill tab), 303 the Sorceress orbs
(life of the Jackal .. of the Colossus 41-60, or mana Lizard's .. Great Wyrm's 61-80), 304 the paladin shields (all
resistances Shimmering 5-10 .. Chromatic 35-45 at level 50, or attack rating with enhanced damage Sharp .. Knight's
101-121 / 51-65 %), 305 the Necromancer heads (poison, of Blight .. of Anthrax), 306 the Warlock grimoires (magic
damage of Shadows .. of Nightmares 21-30, or fire damage of Ember .. of Inferno 16-32); 301 no base has. The top rows
of each (Chromatic, Colossus, Great Wyrm's, Anthrax, Nightmares, Inferno, the +3s) are not rare rows. Perfect rolls
only put the value of the row the game picked at its top: Joshua's three superior Sacred Targes of item levels 96 to 99
(Xeen.d2s, 2026-09-30) had Shimmering at 10 twice and Fine (60 / 30 %), and he had seen Scintillating at 30. The twin
is hooked: for the fresh expansion item whose quality step ran last on the thread (the quality step's hook marks it,
the superior kind's mark; the generator runs that step first for every item and hands both the same unit), it calls
the original with apply 0, keeps the best row of the pick's family among the automagic rows (best_affix with the
automagic range: the same group, class, stats and candidate tests, spawnable not asked, as the generator does not
ask it), and answers that id; the generator writes it and applies its row (perfect rolls then put the values at their
tops). The kind stays the game's pick (Joshua's choice for all three bases with two kinds): a paladin shield's all
resistances become Chromatic (+45 with perfect rolls) from affix level 50, which on a Sacred Targe (qlvl 63) is item
level 75, Prismatic 25-35 on a rare one, and attack rating with damage (the game picks it 12 times in 42 from affix
level 50) Knight's. sites.cpp checks that the twin calls the affix picker's two D2RCore pickers. Checked without the
game (scratchpad harness/, 2026-09-30): the plugin's sites.cpp and mem.cpp over the dump, the twin's signature once at
0x58AE80 and the check passing; a port of best_affix over the loader's compiled automagic and Properties rows at affix
levels 37, 49, 93 and 99, rare and not: every pick of a group goes to the top of its own family within the level
window (the list above; Scintillating at 37, Prismatic at 49 or on a rare).
Every kept row must be one vanilla could have picked (Joshua's requirement: every item possible in a vanilla game).
Checked 2026-09-27: D2RCore's picker calls the game's own 0x3D4220 (item types), 0x3D3670 (apply), 0x36CD50 / 0x36CDE0
(slot ids), 0x374130 (item class), 0x314110 (Items row) and 0x300A90 (data tables) through its routine table (D2RCore
.data 0x6FF370.., {pointer set at run time, game RVA, 0} records); the exe's own picker 0x58C940 (vanilla, no callers
now) filters exactly as D2RCore's does (spawnable, version, level window, rare-only for 6/8/9, 0x3D4220, frequency,
class 0xFF / item class 8 / equal, the item's prefix and suffix groups; weight frequency x level on a magic-level base)
and works out the affix level the same way (0x36CCF0: item data +0x38, at least 1; 0x371930: Items +0x10D). The kept
row shares the pick's group and class (so the class and group tests pass as for the pick) and passes every other test
itself, including a weight above 0. No row with a frequency has a level below 1 in 3.3. An exhaustive run over the
loader's compiled rows (vanilla's filter written out separately; 74 base type / magic level pairs, affix levels 1..99,
magic / rare / crafted, both sides, random other groups on the item): 1,357,967 picks, 752,758 kept another version,
none outside vanilla's candidates. Later steps (ethereal, sockets, class skills) do not look at affixes, and the
picks after it see the same groups, so the rest of the item comes out as for that pick. The item's own seed (in
memory only, see Item seeds) would not make the kept row again, as with perfect rolls and max affixes.
