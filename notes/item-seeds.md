# Item seeds

An item's two seeds and the one a save keeps, the seeds in Joshua's saves (tools/stash_seeds.py), and the model
of the item generator (tools/seedmodel). The rule they come from is CLAUDE.md's "Only the saved seed is
chosen"; the loot switches that make the items are in `notes/loot.md`.

## Item seeds

Item seeds (read 2026-09-27, settled with Joshua's saves and runs 2026-09-28). An item has two seeds, two outputs in a
row of the game's RNG at its creation: U, then S = low32(U x 0x6AC690C5 + carry) with a carry below the multiplier.
- The unit's (U, unit +0x30) rolls what item init rolls, in this order: for an armor the durability (roll(maxdur >> 1),
  no step for a base with 0 or 1), then the base defense (minac + roll(maxac - minac + 1)); for a weapon a stack's
  quantity, then the durability; for other stackables the quantity; for gold its amount; then the picture variant
  (rings, amulets, charms, jewels). A low quality item rolls its lowered durability on the same stream afterwards and
  keeps 75 % of its base defense.
- The item's own (S, item data +0x10) rolls everything the generator does: affix picks, every value, class skills,
  ethereal, sockets, the automatic affix, the unique or set row.
- A save keeps U only: the writer's save form writes 32 bits of unit +0x30 and the reader puts them back; nothing
  writes S. Seen in Joshua's saves (2026-09-28): the log had both seeds of 12 items; the three he kept (an amulet, a
  small charm and a ring: unit seeds B1179513, AB53AC61, 9202FB6F) have their unit seed in Xeen.d2s (one in the shared
  stash too), and none of the 12 item seeds is in any file, at any bit offset. So nothing is tied to S later: in a
  session it stays in memory (a cube upgrade remakes an item from both seeds), and what it is after a load was not
  read (the exe draws one when the unit is made; D2RCore's side of loading was not read).
- What a save's seed can say of an item, then, is what U rolled: an armor's base defense and the picture (the
  durability and the quantity change in play). The loot switches act in the generator, on S's stream, so nothing
  they do is contradicted by a save; the one thing U rolls that a switch wants is an armor's base defense.
- The unit seed is chosen (itemseed.cpp, the item creation hook), only for this: a request that is not a restore and
  came without the routine's seed argument, under perfect rolls, for a class that is an armor (its Items row's type
  or type2 counts as type 0x32 through the ItemTypes rows' Equiv1 / Equiv2, the game's own test; the rows through
  the loader, on the game thread) with maxac above minac. Random unit seeds are tried (a random start, then an odd
  stride) until one rolls maxac by the two rolls above; S is U x the multiplier plus a random carry below it; both
  go into the request (+0x58 / +0x5C), the original is called with its third argument 1, and the request gets its
  own two back. Item init then rolls the durability, the defense and the picture from U itself: nothing is written
  to the item. Every other request goes to the game as it came.
- The cost: one seed in (maxac - minac + 1) fits. The widest range in 3.3 is 115 (213 of the 217 armor rows have a
  range); a seed takes about 100 tries of two multiplications, 0.1 microseconds, at most some thousand tries.
  No thread, no wait, no file (tests/test_itemseed.cpp: the stream against an independent implementation, a top
  seed for every armor row, and each roll against the seed model).
- Every armor made so is checked: it carries U (its own seed may be another by then: a generator step that fails
  sets the item's seed again, 0x442820), and its base defense (GetUnitBaseStat 31) is maxac; maxac + 1
  with enhanced defense among its properties (0x3D5AC0: a superior armor, most uniques); half as much again when
  ethereal; three quarters of maxac when of low quality. The first four are logged; one that differs is a warning,
  and the third turns the choice off for the session (new armor then keeps the game's own seeds and its rolled
  defense). In the game (2026-09-28, the earlier plugin's check of the same rolls): 74 of 74 armors had the base
  defense their unit seed rolls, 24 of them with enhanced defense.

## Seeds in the saves

Seeds in the saves (2026-09-28; tools/stash_seeds.py). Asked: "inspect the offline stashes ... and fix any items that
have invalid item seeds attached to them". The stash files of the save folder (`Saved Games/Diablo II Resurrected/
mods/D2RMM` in the prefix):
- ModernSharedStashSoftCoreV2.d2i, the RotW characters' shared stash: sections of a 64-byte header {0xAA55AA55, 2, the
  format 105, the gold, the section's size, a byte for the kind of tab: 0 items, 1 the materials tab, 2 a record that
  is no list of items}, then "JM", a count and the items. SharedStashSoftCoreV2.d2i is the other characters' (three
  empty tabs).
- SharedStash.d2x, Joshua's collection: a PlugY-format file ("SSS\0" "02", the gold, 256 pages of "ST", flags, a
  name, "JM", a count, items of the 1.10 format with 3.3's bases and stats). The game lists it as it lists every file
  of the folder ("Created save file SharedStash.d2x in container SharedStash", blz-log.txt); no `.d2x` is named in the
  exe, D2RCore or the loader, and the file's date stayed at its copying (2026-09-27 16:29) over the games played
  since. Another tool keeps it.
An item's seed is judged by what item init rolls from it (the order above; arrows and bolts, the item types with a
Quiver, ItemTypes +0x0E, roll their quantity and nothing else): the base defense and the picture must be the save's.
Found in the two stashes (1,586 items with a seed): all 147 pictures (rings, amulets, charms, jewels) as their seeds
roll them, and the durability of 411 of the 452 armor pieces and weapons that are not ethereal (the others worn,
mended or with more of it by a property); of 317 armor pieces 200 have enhanced defense (the top plus one for any
seed), 7 no range, 25 a seed that rolls the top they have, and 85 (10 in the modern stash, 75 in the .d2x) had the top
with a seed that rolls less. No armor has less than its top: the collection grew under olegbl's PerfectDrops (it
writes minac = maxac into armor.txt, so every seed rolled the top then), and the modern stash's ten were in it by the
loader's backups of 2026-09-27 21:27Z (nine) and 2026-09-28 14:19Z, before the unit seed was chosen as it is now
(perfect rolls wrote the defense after the roll, see Dead ends); every armor put in later has a seed that rolls it.
- The 85 got new seeds: the first seed after the old one, the plugin's odd stride apart, that rolls the defense the
  item has, and the durability too where the save still has one item init can have rolled (68 of them), and that no
  item of the stashes or the characters has. Copies of one item (one seed, base and defense: the runeword bases) got
  one seed. 32 bits an item were written, 44 and 319 bytes; both files were read again: the same items, every new
  seed rolling its item, and by the arithmetic of src/itemseed.h too. The originals, the tool's log and the files'
  SHA-256 are in `.save-backup-20260928-stash-seeds/`.
- The characters (asked next: "do the two characters as well"): Xeen.d2s had 4 such armor pieces and Vacate.d2s 6.
  Eight are copies of the collection's (the Shako, the Tiara, the Monarch and Dusk Shroud runewords) and got their
  copies' new seeds (`--copies` with the stash files as they were and as they are); Xeen's rare Dark Tome and
  Vacate's rare Greaves got seeds of their own. Written: the seeds and the header's checksum, 24 and 32 bytes; read
  again as the stashes were. The originals and Xeen.d2rl are in `.save-backup-20260928-character-seeds/`.
- Xeen.d2rl was left as it is, so it names a .d2s that is no more (see the sidecar under Loader facts learned): the
  loader then shows Xeen without the mod and plugin badges and asks nothing at the launch, and the next save writes
  a new sidecar, its history carried on from the old one. Its seal is a signature; it is not to be forged.

## The item seed model

The item seed model (tools/seedmodel; research, not in the plugin). For a day (2026-09-27 to 28) the six loot switches
changed nothing in the generator and chose both seeds instead: a model of the generator said what each item seed
makes, searcher threads walked the 2^32 seeds per kind of item, the seeds found were kept in a file, and the first
item of a kind waited for its seeds. Joshua ended it (2026-09-28): only the seed a save keeps has to agree with an
item, and looking seeds up while playing froze the game (an item waited up to the setting's 5 s; a unique with many
values has few seeds or none). What it found stays true and is kept:
- itemgen.cpp follows the generator roll by roll for a request (class, item level, quality, flags, version,
  difficulty, bank, game type, ladder) over copies of the game's tables: the quality that comes out, the affix ids,
  the unique / set / superior row, ethereal, sockets, the skill lines, each value, the RNG's state at the end. Not
  covered: classic items (version < 100), a request without a quality or with quality 1 or 9, quest items, a mod
  that is a property group or function 25, class skills outside bank 3's lists, a unique with a drop condition
  (+0x90), some item types in the normal step.
- Against the game (Joshua's runs, 2026-09-28, Hell, all areas terrorized, item levels 96 to 99; game type 3, ladder
  0; drops ask version 101, flags 0, mode 3): over 1,000 items made from the game's own seeds and over 1,000 made
  from chosen ones, every one as the model said. The plans' prints worked out from the loader's compiled files are
  the game's (60 of 60), though some rows' own prints differ (fields the model does not read).
- Vanilla's own picker (0x58C940, no callers now: D2RCore's took its place) rolls as D2RCore's does: the coin step,
  the candidates in table order with the same tests and weights (511 kept at most), roll(total + 1), the walk with
  the last candidate when the weights run out.
- How many of the 2^32 item seeds give everything (all six switches, Hell, item level 85, every sixth class): asked
  superior, a median of 8 million; magic 720,000; unique 1.4 million; rare 128 (a tenth of the kinds under 20). None
  at all: the rare items and magic orbs that roll class skills (three lines at +3 cost about 1 in 10,000) with all
  six switches as a drop. Tomb Reaver (class 256): about 214,745,792 seeds make it ethereal, one makes every value
  its top (0xAD9D53B3), none both.
- The game makes a rare in a second way, Charsi's imbue (request flags 0x20 and 4 or 2): the class skill bonus is the
  item level and ethereal is for sure or never; a rare bone wand with everything has no seed as a drop and about
  9,600 as an imbue. Nothing in the game makes a magic, set or unique item ethereal for sure (request flag 4 is the
  imbue's and the cube's).
- The tools: `make seedfinder` (tools/seedmodel/seedfinder.cpp, the walk over all seeds per kind, threads),
  `make seedmodel-test` (test_itemgen.cpp: 285 plans, 230 searches). A Python model written from the decompiled code
  and the C++ one agree on 19,376 cases (scratchpad model/).
