# Test checklist (Joshua runs it)

The items Joshua runs, one a feature, with the log lines to look for. A handover's checklist takes the items of
what changed; a new feature's item goes at the end.

1. Log: sites resolved (all exactly once), hooks installed (regen, ExecuteEvents, FinalizeDamage, death
   penalties, GetManaCost, PLAYER_AddExperience, hireling experience, ITEMS_ShouldRemoveOnUse, item quantity update, inventory item
   name, item creation, class item skill bonuses, superior kind test, magic / rare / crafted affixes, affix picker,
   automatic affix picker, curse skill step,
   Cursed monster modifier step, vendor payment, client's portal trip, portal use, portal town end, town portal
   cast, wake in town, client's NPC menu, the cube's free of an ingredient, Clear Sockets' free of the socket
   contents, the transmute's call of the cube's product routine (these three "(the call; the routine at ... is not
   hooked)"), the pick-up's item notice (only once a switch asks for it: item 34), enemy test,
   kept target, AI dispatcher, killself timer, automap's marker decision, item requirement test, resistance of a hit,
   client's mod loop, monster mod add, monster mod test, monster mods run), "the item writer
   sends every item's real level to the client", "thread service: UI work accepted", "character: N presets in ...".
   No line begins with "seeds:" any more.
2. F7 panel; Esc menu shows it automatically; the Character section shows the class and points once in a game.
   The first time it shows, the log has "dx12: panel renderer ready (device ..., the swap chain's, queue ...)" (on
   a Windows that gives no device from the swap chain: a warning "the game's swap chain gives no D3D12 device ...
   the panel takes its command queue's", then "..., the queue's, ..."); a panel that does not show says why in a
   "dx12:" warning or error. The log names the GPU ("overlay: the game renders on NVIDIA GeForce RTX ... (vendor
   0x10DE, ...)"), and F7's line ends "(the Present hooks saw N frames, the panel's swap chain's last X ms ago)",
   X a few ms. A panel that is up and not drawn for a second gets one account ("overlay: the panel is up and nothing
   has been drawn for ..." and the lines after it): send it. With frame generation in the driver (NVIDIA Smooth
   Motion) or an overlay that presents the game's frames itself, "overlay: the game's frames now reach the screen
   through swap chain ... - the panel follows them" and the panel shows; with an overlay whose hook took Present's
   place without leading on to the panel's (RTSS), "overlay: the game's frames go to DXGI past the panel's Present
   hooks (8 in a row; Present's entry ...) - the panel is drawn from the game's present routine" and the panel shows
   (item 44). At the start: "overlay: dxgi.dll ...
   (C:\WINDOWS\SYSTEM32\dxgi.dll), d3d12.dll ... (C:\WINDOWS\SYSTEM32\d3d12.dll)", and as the game's frames are
   first seen "overlay: the game's command queue is the D3D12 runtime's in C:\WINDOWS\SYSTEM32\D3D12Core.dll" (no
   warning that it is Windows 7's).
3. God mode in a pack; infinite mana with a costly skill (orb must not move); speed 0/100/300;
   exp: kill at 1x then 10x and at 1000x and compare the Status note ("Experience: N x 1000.00 = M"); with a
   mercenary along its gains are scaled too ("Experience: your mercenary's N x ...") and its level chases yours (a
   big kill can put it a few levels ahead, where it stops gaining until you pass it: the game's own gate); the
   console status reads "exp=x1000.0 (N gains scaled, M the mercenary's; K kills at their full worth)". A kill's
   full worth (log: "sites: kill experience: what a kill gives one receiver 0x44ECE0 / experience: a level's high-level
   ratio (ExpRatio) 0x3009D0" hits=1 each, "sites: kill experience its level penalty gives two equal levels the whole
   amount ...", "hooks: experience ratio hooked at 0x3009D0", "hooks: kill experience hooked at 0x44ECE0", "hooks: the
   experience multiplier counts a kill at its full worth ..."): a new character, or one past level 80, at 1000x: the
   first four kills say "experience: a kill counts its full worth for you: N (level L against a monster of level M; the
   game's own reductions would leave K)", K far below N past level 70 or against monsters far below you; levels come as
   fast at 90 as at 50 (a few kills of Hell monsters a level), and a monster ten or more levels below you gives its
   whole worth times the multiplier, not 5 % of it; at 99 nothing is gained (the game's own);
   exit before death: potion, "armed", lethal hit ->
   character screen, no death counted; settings persist across restarts. Movement speed across games, without
   closing the game in between: 100, Save and Exit, load a character: as fast at once ("movement speed: base
   velocitypercent 100 -> 200 (bonus 100% on the game's own 100; a game's character, which starts without it)");
   lower it to 0: normal speed, not slower ("... 200 -> 100 (bonus 0% on the game's own 100)").
4. Health bars: a bar over each enemy, none over town folk, minions or the mercenary, or hydras (the Council
   Members' in Travincal and Baal's waves, a Sorceress's; DEV log "health bars: monster class 351 cannot be attacked -
   no bar", 351..353 are the hydras); bars follow while running,
   hide under the inventory's half, hide with Esc; boss bar near an act boss (log: "health bars: rotw MonStats ...
   prime evils: Andariel (156) ...", "projected points are WxH render pixels").
5. Loot (log: hooks TreasureClassDropCore / item generation quality step / property roll / item creation,
   "the property roll's 8 choice sites call it", "loot filter manager 0x1BF9D0", "unique dropped bits +0x3638",
   "ground item removal bound, loot filter bound"): with the loot filter switch every normal monster drops and only
   what the profile shows ("loot: monster ... hidden by the loot filter ... added"); opening the filter editor logs
   "loot filter editor open"; extra drops 3 adds three per kill and per chest/barrel; perfect rolls: identified
   drops at the top of their ranges ("loot: perfect roll ..."), armor at max base defense (18), Hellfire Torch classes
   still vary, and so does Wraithstep's "+1 to <tab> Skills" (Demon, Eldritch or Chaos; it was Chaos every time
   before 2026-09-29), a runeword made by socketing is maxed; all superior: white weapons/armor drops and vendor normals are
   Superior; all ethereal: non-set weapon/armor drops are ethereal, vendor stock is not; all socketed (log: "sites:
   socket roll: request flags ... hits=1", "settings: ... socketed=1"): every white and superior weapon, body armor,
   helm and shield that drops is socketed, with varying counts (1 up to the base's maximum for its level; never above
   3 in Normal, 4 in Nightmare), vendor normals too; throwing weapons, gloves, boots, belts, jewelry, magic and better
   items are unchanged, and a new character starts with its usual unsocketed gear.
6. Combat (log: "game: respec bound, point spenders bound, antidote cure bound", "settings: damage=x..."):
   damage x10 - monsters die ten times faster, from spells, missiles, melee, poison and your summons; the console
   `cabbycodes` status shows "N hits scaled". Invincible mercenary / minions: let a pack hit them, life stays full,
   no poison, no deaths ("pet hits taken away"). Cannot be frozen: a cold monster's hits do damage but never slow
   or freeze you; cannot be poisoned: no green life orb from poison; get poisoned with it off, then switch it on
   with F7 while playing: the orb turns red at once ("cannot be poisoned: the poison on you ended (1 stat list
   taken off)", status "1 poisons ended"); several poisoners at once end together.
7. Consumables (log: "hooks: ITEMS_ShouldRemoveOnUse hooked", "the item-use effect takes a tome's charge at 0x5817CC
   as expected", "consumables: bank N Items: ... potions (by their item types)"): a TP scroll read from the
   inventory, the belt and the TP hotkey stays; a TP tome's count stays after right click, hotkey and skill cast
   ("consumables: a town portal tome keeps its charge"); identify scroll and tome likewise; potions from the belt
   (1-4), the inventory and shift+click to the mercenary stay; merging two tomes still moves the charges; a
   Potion of Life or Book of Skill is used up.
8. Character: Save a preset from the Esc menu - it is in the list at once ("character: preset 'x' saved").
   Reset skills and attributes (confirm) from the Esc menu - the panel says it waits for the menu to close; close
   it: the respec sound, all points to spend ("character: respec - N attribute points and M skill points"); with
   F7 in the running game it happens at once. Reset, then Load the preset - the same skills and attributes back
   ("character: preset 'x' loaded - 0 attribute and 0 skill points short"); cabbycodes.presets.txt appears beside
   the settings; a preset of another class is not listed in a game.
9. Keys (log: "hooks: key use hooked", "game: key search bound (key item type 0x29)"): with one key in the
   inventory, open several locked chests (a locked door too, if one turns up) - the key count stays ("consumables:
   a key opened a lock and stays", status "N keys kept"); with the key in the stash or cube, or none, the chest says
   it needs a key; with the switch off the key is used up as usual.
10. Map reveal (log: "sites: ... DRLGROOM_CreateActiveRoom / automap: reveal a room / automap serializer: checked cell
   count" once each, "game: ... map reveal bound, automap save has the checked cell count", "map reveal: ready"): switch
   it on in a game - the automap shows the whole current area within a moment ("map reveal: level N (layer L): R rooms
   revealed, 0 not built, in F frames"); walk or waypoint into other areas (outdoors, a cave, another act) - each fills
   in; go back and forth between two areas and a cave - the reveals stay and no hitch builds up; Save and Exit, rejoin:
   it works again in the new game. Watch for a long hitch on a big area (Arcane Sanctuary, a large outdoor area) and
   for "waits for the automap" lines.
11. Kept between games (log: "sites: ... Show Items key: press / Show Items key: release / Automap key / key binding ->
   key-action table" once each, "game: key actions: Automap bound (D2RCore's wrapper), Show Items bound (D2RCore's
   wrapper), Show Items (Unfiltered) bound (the game's); display modes bound", "remember: 3 of 3 keys can be kept"): set
   the game's Item Name Display and Unfiltered Item Name Display to Toggle; switch the three options on, open the map
   and turn both Show Items on ("remember: the automap now open", "remember: Show Items now on"), Save and Exit, close
   the game, start it again and load a character: the map is open and both Show Items are on when the loading screen
   goes ("remember: pressed the key for ...", "remember: the automap is open as it was (1 press)"). Then close the map
   and turn Show Items off, Save and Exit, load another character: closed and off ("... as it was (0 presses)"). Take
   a waypoint to another act with the map open: it stays open. With Item Name Display on Hold the panel says to set
   Toggle, and Show Items is not kept. With the options off, D2RCore's own behaviour is back (the map closes on the
   first game after a launch).
   Cinematics (log: "sites: panel gate's rules 0x229E930", "game: key actions: ... the game closes the automap as panel
   17 opens"): with the map open, kill Andariel and go east with Warriv (or Duriel and Meshif, Mephisto and the red
   portal, Diablo, Baal): the cinematic closes the map ("remember: a cinematic of the game's closed the automap - it is
   opened again once the cinematic is over"); watch it or skip it: once it and the loading screen are gone the map is
   open ("remember: the automap is open again after the game's cinematic (1 press)"), and no "remember: the automap
   now closed" line. Save and Exit, load: still open. With the map closed before, it stays closed and nothing is
   pressed. With the automap option off the cinematic closes the map as in the game.
12. No durability loss (log: "sites: ... item durability loss (a hit's wear) / Impale: weapon durability loss" once
   each, "hooks: item durability loss hooked at 0x441B10", "hooks: Impale's weapon wear hooked at 0x5590C0",
   "settings: ... durability=1"): note your weapon's and armor's durability, switch it on, then melee a pack for a
   while, hitting and getting hit: nothing goes down ("no durability loss: a hit's wear on your weapon or armor
   skipped"; the console `cabbycodes` status shows "N wear rolls skipped"). An ethereal item keeps its durability too.
   With an Amazon, Impale leaves the weapon alone ("no durability loss: Impale's wear on your weapon skipped").
   Switch it off and the numbers go down again as usual.
13. The D2RMM mod (not the plugin): `make install-d2rmm`, then restart D2RMM (it reads a mod's mod.json only when it
   lists the mods). D2RCabbyCodes has no settings page, and Install Mods logs "D2RCabbyCodes: no game data changed;
   the plugin is installed by D2RMM for D2RLoader (Plugins tab)." The runes read as the game, or another mod (Numbered
   Rune Names), has them.
14. Item level (log: "sites: ... item writer: ShowLevel test / inventory item name (item level)" once each, "hooks:
   inventory item name hooked at 0x1E1D80", "hooks: the item writer sends every item's real level to the client
   (0x37D726: jne -> jmp 0x37D69E)", in a game "item level: bank 3 Items: N rows; 291 weapons, 217 armor pieces and 8
   rings, amulets, charms and jewels get their level (0 already shown by the game's data)", banks 1 and 2 291 / 202 /
   6): with Show Item Level off
   in D2RMM, hover a weapon, an armor piece, a ring, a charm and a jewel - no level; switch Item level on (F7, while
   playing): the same tooltips read "Name (N)" at once, with the item's real level (a new character's starting gear
   is 1; compare a drop from a known area level); a rune, a gem, a potion and a quest item show none. Save and Exit,
   reload: still right. Switch it off: the names are plain again. ("item level: shown after an item's name (level N)"
   the first time.)
15. All areas terrorized (log: "sites: Worldstone Shard: use (terrorize an act) 0x580320 hits=1", "sites: terror
   zones on (game) 0x488C70 / terror zone apply 0x3E2B430 / terror client update 0x4F22C0 / terror removal (kind)
   0x488DF0", "terror: all areas terrorized bound"): a character with Baal dead on its difficulty (Hell to compare
   with a real shard), offline terror zones on; switch it on and load a game: within a couple of seconds
   "all areas terrorized: Act1-Manual .. Act5-Manual applied as manual terror (37 / 34 / 27 / 5 / 22 areas)",
   "Act1-MooMooFarm applied as manual terror (1 area)" and "126 areas terrorized in this game now"; the panel reads
   "Terrorized now: 126 areas". Blood Moor, the Arcane Sanctuary, the Chaos Sanctuary, the Worldstone Keep and the Cow
   Level each say "Terrorized" on entering, with boosted monsters. Play past a rotation (or change the zone with the
   game's `desecrated` console command): all stay terrorized, and no "applied again" line. Switch it off: "all areas
   terrorized: off - the manual terror is taken off this game, the rotation's zone applied again", the panel's count
   drops to the rotation zone's areas, and an area not visited yet in this game comes normal; on again: applied again.
   Save and Exit, load again: applied again. A difficulty without Baal dead: "this game has no terror zones - nothing
   applied" and the panel says so. A real Worldstone Shard with the switch on is refused (its act has no zone left).
16. Max affixes and class item skills (log: "sites: item generation: magic affixes / rare affixes / crafted affixes /
   class item skill bonuses" once each, "sites: affix picker 0x58AE00", "affix slots (prefix/suffix) -24 / -12",
   "most affixes rare 6, jewel 4 (item type 58), crafted 4", "class skill top bonus 180", "game: ... affix picker and
   slots bound", "hooks: max affixes covers magic yes, rare yes, crafted yes", "hooks: class item skill bonuses
   hooked at 0x58AF50", "settings: ... affixes=1"): switch max affixes on, kill monsters and open chests, identify the
   drops: every magic item (charms and jewels too) has a prefix and a suffix ("loot: max affixes: magic item (class
   N, level L) had 1 affix, 1 added (at most 2)"), rares from a high enough area have 6 affixes, three of each ("rare
   item ... had 4 affixes, 2 added (at most 6)"), rare jewels 4, never more; vendor magic stock and gambled rares
   likewise; a crafted item (a Blood or Caster recipe, even at a low character level) has 4 random affixes besides the
   recipe's; uniques, set items and runewords are unchanged. Switch it off: the counts vary again. With perfect rolls
   on, a new class item (an orb, a shrunken head, a pelt, a Barbarian helm, a Paladin shield, a claw, an Amazon bow or
   javelin) has three "+3 to <skill> (<Class> Only)" lines ("loot: perfect roll: class item (class N, level L) rolls
   its skill lines with bonus 180 (the game's was 0)"); the console `cabbycodes` status shows "N class items' skills
   maxed, M affixes added".
17. Best affixes (log: "sites: item generation: affix picker / affix fits the item (item types) / affix table (bank)"
   hits=1 each, "sites: rare step: suffix pick 0x58BD3B", "rare step: prefix pick 0x58BDBC", "affix apply 0x3D3670",
   "game: ... affix table, fit test and apply bound", "hooks: affix picker hooked at 0x58AE00", "hooks: the rare affix
   step's picks go through the affix picker: suffix yes, prefix yes", "hooks: best affixes covers magic yes, rare yes,
   crafted yes", "settings: ... best=1"): with max affixes off, switch best affixes on and play in Hell (or a high
   area), identify drops: life suffixes on amulets, belts, body armor and circlets are "of the Whale" (81-100), on
   rings and helms "of the Mammoth", magic find on boots and amulets "of Luck", on rings "of Fortune", weapon attack
   speed "of Quickness", armor enhanced defense "Godly", weapon enhanced damage "Cruel" ("loot: best affixes: suffix
   N "of the Jackal" (level 1) -> M "of the Whale" (level 50) on item class C, affix level A"; the first four logged).
   Rares too (six affixes with max affixes on: all top versions, "of Luck" never on a rare). In Normal Act 1 the
   versions stay low (an item's level caps them: no level-37 Whale on an Act 1 amulet). Vendor magic stock and
   gambled rares likewise; uniques, sets and runewords unchanged. The console status shows "N affixes upgraded".
   Switch it off: low versions come again. If the loader refuses the rare step patch ("the loader refused to point
   the rare affix step's ... pick"), rare items keep the game's picks.
   The automatic affix (log: "sites: item generation: automatic affix picker 0x58AE80 hits=1", "sites: automatic
   affix picker calls the affix picker's two pickers, with its group", "hooks: automatic affix picker hooked at
   0x58AE80", "hooks: best affixes covers magic yes, rare yes, crafted yes, automatic yes"): perfect rolls and best
   affixes on, all superior too if you like, play in Hell and pick up paladin shields (Sacred Targe, Sacred Rondache,
   Kurast, Zakarum, Vortex Shield): every one reads "All Resistances +45" (Chromatic) or "+121 to Attack Rating"
   with "+65% Enhanced Damage" (Knight's), about 7 in 10 the first; none has less ("loot: best affixes: automatic
   affix N "Shimmering" (level 1) -> M "Chromatic" (level 50) on item class C, affix level A"). A rare paladin shield
   (an imbue at Charsi) reads +35 at most: Chromatic never goes on a rare. Sorceress orbs read "+60 to Life" or "+80
   to Mana", Necromancer heads "of Anthrax" (poison), Amazon bows and spears "+3 to Bow and Crossbow Skills" or "+3 to
   Javelin and Spear Skills", grimoires 21-30 magic or 16-32 fire damage. Save and Exit, load: as they were. Items
   made before this are not changed.
18. The saved seed and no lookups (log: "sites: item creation (CreateItemEx) 0x43CD50 hits=1", "hooks: item creation
   hooked at 0x43CD50"): all six switches on, play where a lot drops (Hell, terrorized areas) for a few minutes: no
   hitch when items drop, uniques and rares included, and every item has everything its switches ask for (six best
   affixes at their top values on a rare, three +3 skill lines on a class item, ethereal, sockets on white items).
   The first four armors are logged: "unit seed: armor class N (quality Q, ethereal) made from unit seed XXXXXXXX,
   found in T tries (U us): base defense D, the top of A..B as that seed rolls it" (every one with `trace = true`);
   the console `cabbycodes` status "unit seed (the one a save keeps): N armor pieces ...". A white armor shows the top
   of its base's defense; one with enhanced defense the top plus one, times its bonus; an ethereal one half as much
   again. A warning "unit seed: armor class ... has base defense D, not the top" or "did not take the unit seed" is a
   roll read wrong: send the log (after three the choice is off for the session, and the panel says so). Save and
   Exit, load: the armor is as it was. Nothing reads or writes cabbycodes.seeds.txt any more (its date stays; it can
   be deleted), and the panel has no wait setting.
19. Extra drops for elites only (log: "settings: ... extra=3 elites=1"): set Extra drops to 3 and tick "Only from
   champions, uniques, bosses and Heralds" under it (the loot filter switch off makes it easiest to count). Ordinary
   monsters and a unique's minions drop as in the plain game, chests and barrels too ("loot: extra drops: monster N
   (kind 0x10) is no champion, unique, boss or Herald - none added", "... object N (kind 0x0) is no ...", the first
   four). A champion pack: every champion drops three more ("loot: monster N (champion, kind 0xD) drop: D dropped,
   0 hidden by the loot filter, 3 extra asked; 3 added in P passes (I items tried, T ms), 0 omitted"); a random
   unique "(unique, kind 0x9)", its minions nothing more; a super unique (Bishibosh, Rakanishu, Pindleskin) "(super
   unique, ...)"; an act boss, Blood Raven, Radament, the Summoner, Izual or Nihlathak "(boss, ...)"; in a
   terrorized area in Hell a Herald "(Herald, ...)" and its minions nothing more. Putrid Defilers (Nihlathak's
   temple, the Worldstone Keep) are ordinary. With the loot filter switch on as well, every kill still drops only
   what the filter shows, and only the elite ones get the three more. Untick it: every kill and chest gets three
   more again. Console: `cabbycodes elites on|off`, the status line reads "extra drops=3 (elites only=1)". A
   warning "loot: no MonStats row of 508 bytes ..." means bosses are not recognised: send the log.
20. Drops picked among what the filter shows (log: no warning that begins "loot: what treasure class", "loot: item
   class ... came out", "loot: asking the loot filter first" or "drop odds:"): the loot filter switch on, 20 extra
   drops, elites only, the grail filter, all the loot switches as you play. The lines read "loot: monster N (unique,
   kind 0x9) drop: 5 dropped, 5 hidden by the loot filter, 20 extra asked; 25 picked among what the filter shows of
   treasure class 'Act 5 (H) Unique C' (390 items in 210 forms it shows; a walk makes 5.00 items, 0.0400 of them
   shown), 0 came out otherwise, 4 questions to the drop core, 1.8 ms; 0 omitted". Every champion, unique, boss and
   Herald drops its own picks and the 20 extra, every one an item the filter shows; ordinary monsters one drop
   each, mostly gold. No hitch at a kill: the times stay at a few ms. Nothing lies on the ground that the filter
   hides (Alt, with the filter's own Show Items). The console `cabbycodes` status: "N drops the filter hides never
   made, M picked among what it shows".
21. What drops (the same run): uniques and set items of the filter's lists; each unique once a game ("... N omitted
   - the treasure class has nothing (left) that the loot filter shows" late in a long game, when a monster's
   treasure class has no unique of the list left and no set item; a new game starts the list again). The five bases
   of the filter come ethereal or socketed as the filter asks, from the monsters that drop plain items (not from a
   champion's or unique's item pick, which is always magic or better). Open the loot filter editor, enable "Show
   Runes", close it: runes drop from the next kill on. A warning "loot: item class C asked for with quality Q was
   to come out with quality R ... and came out with ..." is a form worked out wrong: send the log (the item is kept
   when the filter shows it; too many turn the picking off for the session, and the panel says so). A warning
   "loot: what treasure class 'X' drops cannot be worked out (why)" means that one is rolled for as before.
22. The odds against the game (`cabbycodes dropcheck` in the loader's console, then kill a monster; a hitch of a
   fraction of a second): "dropcheck: monster class N, treasure class 'X' (item level L, ...): 5000 walks in T ms",
   "dropcheck: a walk asks for 5.0000 items as worked out, 5.0000 as walked; K kinds of item and quality worked
   out, J walked", a line a quality ("dropcheck:   unique  W worked out, V walked"), "dropcheck: of the K kinds
   worked out to come 5 times or more, the one furthest off is ... (S times what chance allows) ...", and
   "dropcheck: the odds worked out are the drop core's". Once on an ordinary monster, once on a champion or unique,
   once on a boss, with your magic find on; `cabbycodes dropcheck 20000` for more walks. A warning "dropcheck: the
   odds worked out are not the drop core's" is a routine read wrong: send the log. Nothing drops from the walks.
23. What runs when (log: "ui thread: the loader delivered a UI callback", "thread service: UI work accepted", as
   before). Play the first minutes after a launch, where the DEV build used to stutter: a run's log has some
   hundred "ui message:" lines instead of 2,000, each kind twice ("... (not logged again)" on the second), none with
   command 'MouseMove' or target 'MonsterHealth'; "health bars: N monsters known ..." at most six times a game (the
   sixth says "not logged again in this game"). A line written late says so ("(made 312 ms earlier)"): some at a
   game's load are to be expected, none while playing. Then the features as before, each of which now waits for
   something to happen: walk or waypoint into a new area - its map fills in with its first frames (item 10); press
   the Automap key and the Show Items key - "remember: the automap now closed" comes at once (item 11); switch
   Reveal the map on with F7 in an area not revealed - it fills in at once; save a preset from the Esc menu - in
   the list at once (item 8); change a switch in the panel and close the game within a second - the setting is in
   cabbycodes.toml; exit before death leaves the game as promptly as before (item 3). In town, and with both health
   bar switches off, no bars; leave town - bars at once; Esc - they hide, and are back as the menu closes.
24. The cost, timed (`cabbycodes perf` in the loader's console, then keep playing; `cabbycodes perf 30` for longer):
   ten seconds later the log has the lines that begin "perf:": one per piece with its runs, "us each", "the longest"
   and "ms in all", "monsters met" and "bars made" a walk, and the sum "perf: in the game's frames X ms of 10000 ms
   (P %), U us a frame over N frames; on the server thread's ticks T ms; writing log lines in either L ms". Once in
   a town and once in a fight with a screen of monsters. To expect: "map reveal" and "automap and Show Items" run at
   every frame but "of them looking" only a few times (once a second, and at keys and areas); "UI message (each)"
   well under a microsecond; the health bars and "frame drawn over it" the two that count in a fight, nothing
   drawn in town; L at 0. Send the lines: they say whether the walk of the monsters or the frame drawn over the
   game's is worth more work. With `trace = true` in cabbycodes.toml every line is written by the thread that made
   it, as before (for a crash hunt): the same sample then shows the log lines' milliseconds.
25. The log's switch and level (log: "settings: ... log=1/info trace=0"). F7, section Diagnostics. Untick "Write the
   log": the log's last lines are "The log OFF (panel)" and "log: switched off - from here on nothing is written
   ...", the dropdown beside it is greyed and the line under it reads "off: nothing is written"; playing on adds
   nothing (kill, change area, open the map: no "loot:", "event", "map reveal:" or "remember:" line).
   `cabbycodes perf 5` in the console still writes its "perf:" lines, `cabbycodes dropcheck` its "dropcheck:"
   lines. Tick it again: "log: switched on - information, warnings and errors are written", and the lines come
   as before, the first of each limited kind included ("loot: monster ... drop:", "unit seed: armor class ...").
   The dropdown, "The least severe lines to write": pick Warnings - "Log level Warnings (panel)" and "log: from
   here on warnings and errors are written" are the last information in the log, the line under the dropdown
   reads "written: warnings and errors", and playing on adds no [INFO] line (a [WARN] or [ERROR] one would still
   come; none is to be expected in a game that goes well). Pick Errors: "log: from here on errors only are
   written". Pick Information: "log: from here on information, warnings and errors are written", and the lines
   come again. Leave it at Warnings, Save and Exit, close the game: cabbycodes.toml has log_level = "warning".
   Start the game: cabbycodes.log begins "CabbyCodes v...: the log takes warnings and errors (log_level =
   "warning") ..." and has no [INFO] line after it; everything works as with the whole log (the panel's switches,
   the hooks: the cheats act). Untick the log, close the game, start it: one line, "CabbyCodes v...: the log is
   off (logging = false) - nothing is written ...". Tick it in the panel: "log: switched on - ...", and from there
   on the lines of the game being played (not the sites and hooks of the start: start again for those).
   `cabbycodes log on|off` and `cabbycodes loglevel info|warning|error` do the same from the console; the status
   says "log: written, level warning (warnings and errors)" or "log: off, level ...".
   A new install: with the game closed, move d2rloader/config/cabbycodes.toml aside and start the game. The new
   cabbycodes.toml is the shipped one (its comments and all) with logging = true, cabbycodes.log begins
   "CabbyCodes v... loading: ..." and goes on with the sites and hooks lines, and "Write the log" is ticked. Close
   the game and put your own file back.
26. Cannot be cursed (log: "sites: curse skill: step for one unit 0x55A7E0 / Cursed monster modifier: Amplify Damage
   step 0x4A06B0" hits=1 each, "sites: curse apply 0x433D20", "sites: curse steps state at context +0x58; the
   Cursed modifier casts skill 66, a skill's state at row +0xA2", "hooks: curse skill step hooked at 0x55A7E0",
   "hooks: Cursed monster modifier step hooked at 0x4A06B0", "settings: ... uncursable=1", in a game "curses: bank 3
   States: 232 rows; 13 curses that can be cured (states 9 19 23 27 55 56 57 58 59 60 61 113 114); the Cursed
   monster modifier puts on state 9"). With the switch off, get cursed (the Oblivion Knights of the Chaos Sanctuary
   or the River of Flame; the succubi of Act 5; a unique monster that is Cursed), then switch it on with F7 while
   the curse is on you: the curse's mark over your head goes at once ("cannot be cursed: the curse on you ended
   (state 9: 1 stat list taken off)"). Stay among them: no curse lands any more ("cannot be cursed: a curse (state
   N) was not put on you", the first four; the console `cabbycodes` status counts "N curses kept off and M ended").
   Take a shrine (armor, combat, experience, a resist shrine): its bonus comes and lasts as always. Your own curses
   on monsters still land. Your mercenary can still be cursed. Switch it off: curses land again.
27. Infinite gold (log: "sites: vendor payment (gold taken) 0x5416D0 hits=1", "hooks: vendor payment hooked at
   0x5416D0", "settings: ... gold=1"). Note your gold and your stash's. Buy a potion, then something dear: the gold
   stays ("infinite gold: a price of N gold was not taken", the first four). Shift-buy a stack of potions, buy scrolls
   with a tome in the inventory (they go into it); gamble; repair one item and Repair All; have Cain identify (before
   he is rescued on that difficulty he charges); hire a mercenary, and bring a dead one back: nothing is taken, the
   stash's gold neither. Something dearer than all the gold you hold is refused as in the plain game ("not enough
   gold"): that is the game's own test. Sell an item: the gold comes. Switch it off: the next purchase costs.
28. Home town (log: "sites: town portal: cast / portal: the one made at the destination / portal: use / move a
   player to a level / act made for the game / waypoint: the character has it / wake in town (after a death) /
   client: portal trip ahead of the server" hits=1 each, "sites: portal pair maker 0x432CE0", "object destination
   setter 0x3E2B020", "sites: town portal object class 59, town spot 11, state after a use 102, class at context
   +0x20, acts at game +0x190, the other end's level at a client's portal +0x1BE", "sites: a death's wake a player
   in mode 17, moved to its act's town at spot 0", "game: town travel bound ...", "home town: bound (portals of
   object class 59, a town's portal spot 11; a death wakes a player in mode 17 at a town's spot 0)", "hooks:
   client's portal trip hooked at 0xFE1F0", "portal use hooked at 0x58F680", "portal town end hooked at 0x435DD0",
   "town portal cast hooked at 0x46FA70", "wake in town hooked at 0x4B6160", "settings: ... home=5", in a game
   "home town: bank 3: 5 acts, their
   towns levels 1 (waypoint 0), 40 (waypoint 9), 75 (waypoint 18), 103 (waypoint 27), 109 (waypoint 30); 138
   levels"). With a character that has all five towns: F7, Quality of life, "Home town": Act V - Harrogath.
   Portals: in Act 1 (the Cold Plains, say) read a town portal: a short hitch the first time in a game ("home town:
   act 5 made for this game"), the portal's label names Harrogath ("home town: the portal leads to Harrogath (level
   109, not the game's own 1); the portal there leads back"). Step in: the loading screen of an act change, you
   stand in Harrogath beside a blue portal ("home town: a portal from act 1 into act 5 used: the character taken to
   Harrogath, where the portal leads"). The mercenary came along. Step into the blue portal (where the game
   stopped on 2026-09-29): "home town: the portal in level 109 leads into act 1 (level 3): the client makes no trip
   of its own and asks the server", then "home town: a portal from act 5 into act 1 used: the character taken to
   the Rogue Encampment, the game's own use takes it on to the portal": an act change's loading screen, you stand
   where you read the scroll, and both portals are gone, as always. Should the game stop there again, d2rloader.log's
   last line says why (a line "Outdoor map generation stopped ..." is the client's own trip again). Read one in
   Harrogath's own act (the
   Bloody Foothills): the game's own, no act change, no log line. Choose Act IV and read one in Act 5; choose "The
   town of the act you are in": the game's own everywhere. Cast twice in a row in the field: the first pair goes as
   always (the portal in the home town too).
   A death: home Harrogath again, die in Act 1 (no portal open) and press Esc: the loading screen of an act change,
   you wake in Harrogath where a game that starts in Act 5 puts you, whole ("home town: a death in act 1: the
   character woke in Harrogath (level 109), taken on from the Rogue Encampment, the game's own"; the console's
   status reads "1 wakes at home"); the mercenary is with you; your body lies where you died
   (the waypoint and the walk back, and it gives you your gear as always). With a portal read before you died: it
   stands in Harrogath when you wake, and takes you to where you read it. Die in Act 5: you wake in Harrogath as
   always, no log line. With exit before death on you never die: switch it off for this.
   Not reached: with a character that has not reached Act 5 (or a classic one) the choice reads "(not reached)" in
   the picker's list, a portal leads to its act's town ("home
   town: the character has not the waypoint of Harrogath - the portal leads to ...") and a death wakes it in the
   town of the act it died in ("... - it woke in ..., the game's own").
   Kill Duriel and read a town portal in his chamber: Lut Gholein ("home town: the game put the portal in level 40
   itself ..."). The console: `cabbycodes home 4`, `cabbycodes home 0`, and the status line "home town: home=5
   (Harrogath); the character has the town waypoints of acts 1 2 3 4 5 and stands in act 1; N portals made to the
   home town, M uses across acts (J the client left to the server), K wakes at home". A warning that begins "home town:" (an act that could not be
   made, a move that did not arrive, a portal that could not be made) is a routine read wrong: send the log. If the
   log says "hooks: the home town leaves a death's wake to the game", portals work and a death wakes you as the game
   has it.
29. Imbues, sockets and personalizing without their quests (log: "sites: NPC record (by class) 0x3971A0 / server: an
   NPC's item service 0x4FC230 / client: an NPC's menu opened 0x1141D0" hits=1 each, "sites: NPC item services 43
   records of 28 bytes at 0x237EA60, the service at +0xB (imbue 1, sockets 2, personalize 3), its quest at +0x10
   (at most 42, asked for flag 1); the client's menu rows of 24 bytes at 0x22A70E0", "npc services: imbue: Charsi
   (class 154, record 2 at 0x237EA98) does service 1 for quest 3; the client's row 3 puts it in menu 3 with
   0x109100 (the entry runs 0x10DD30)", "npc services: sockets: Larzuk (class 511, record 38 at 0x237EE88) does
   service 2 for quest 35; the client's row 5 puts it in menu 39 with 0x109300 ...", "npc services: personalize:
   Anya (class 512, record 37 at 0x237EE6C) does service 3 for quest 38; the client's row 6 puts it in menu 41
   with 0x109400 ...", "npc services: 3 of 3 bound", "hooks: client's NPC menu hooked at 0x1141D0", "settings: ...
   imbue=0 addsockets=0 personalize=0").
   Larzuk first, with a character in Act 5 that has not done Siege on Harrogath or has used its reward: talk to
   him with the switch off: no Add Sockets. F7, Cheats, tick "Infinite sockets (Larzuk)", close the panel and the
   Esc menu ("npc services: sockets: no quest asks for it now (quest 35 taken out of Larzuk's record)"). Talk to
   him: Add Sockets is in his menu ("npc services: Larzuk offers sockets (the entry put in the menu; the quest is
   not asked)", the first four). Pick it, click a white weapon or armor piece whose base can have sockets,
   confirm: it has the most sockets its base can have at its level. Talk to him again: Add Sockets is there
   again; a magic item gets one or two, a rare, set or unique one; an item that has sockets is refused, as in the
   game. The quest log is as it was. With a character that has the reward unused: socket three items with the
   switch on, switch it off, talk to him: Add Sockets is there once more (the quest's own), and gone after it is
   used. Switch off ("npc services: sockets: quest 35 asks for it again (put back in Larzuk's record)") and talk
   to him without a reward: no Add Sockets. Switched off while his menu is open the entry stays until the next
   talk, and picking it then does nothing to the item.
   Charsi (the Rogue Encampment; "Infinite imbues (Charsi)"): Imbue in her menu without Tools of the Trade; a white
   item without sockets comes back rare, again and again (with perfect rolls, max and best affixes on: six top
   affixes at their top values). Anya (in Harrogath once she is freed, Prison of Ice; "Infinite personalizing
   (Anya)"): Personalize in her menu without Betrayal of Harrogath (Nihlathak alive, or the reward used); the item
   has the character's name; an item that has a name is refused.
   Save and Exit with the switches on, load: all three work in the new game. The console: `cabbycodes addsockets
   on|off`, `imbue on|off`, `personalize on|off`, and the status line "npc services: imbue (Charsi)=0, the quest
   asks, offered 0 times; sockets (Larzuk)=1, no quest asks, offered 3 times; personalize (Anya)=0, ...". A switch
   that is greyed with a reason beside it, or a warning that begins "npc services:" or "sites: ... an NPC's item
   service ...", is a table or a routine read wrong: send the log.
30. Infinite cube ingredients (log: "sites: cube: a recipe's products (ingredients used up) 0x5269C0 / cube: the
   transmute's call of the product routine 0x4F27BD / item free (on no inventory, not on the ground) 0x43EC10 / item:
   what is in its sockets freed 0x48FA40 / quest reward: an item handed to a player 0x517530" hits=1 each, "sites: cube
   ingredients the calls hooked: the transmute's of the product routine 0x4F27BD, the product routine's of the item free
   0x527D0A and Clear Sockets' 0x5270FA; an item handed over: grid 0x34A410, spot 0x3865B0, move 0x471500, notice
   0x535F60, charm 0x3E2B61C, refresh 0x470C90; at the feet: place 0x34A040, spot 0x43DE10, put 0x43DD00; socket
   contents kept: first 0x388C10, taken out 0x389820", "game: item handover bound (...), socket contents take-out
   bound", "cube: bound (the transmute's call of the product routine at 0x4F27BD, its call of the item free for an
   ingredient at 0x527D0A; Clear Sockets' socket contents kept too)", "hooks: the cube's free of an ingredient hooked at
   0x527D0A (the call; the routine at 0x43EC10 is not hooked)", "hooks: Clear Sockets' free of the socket contents
   hooked at 0x5270FA (the call; the routine at 0x48FA40 is not hooked)", "hooks: the transmute's call of the cube's
   product routine hooked at 0x4F27BD (the call; the routine at 0x5269C0 is not hooked)", "settings: ... cube=0"). F7,
   Cheats, tick "Infinite cube ingredients"; open the cube and the inventory.
   Three runes of one kind (three El Runes): Transmute: the next rune in the cube, the three El Runes back in the
   inventory ("cube: a transmute kept 3 ingredients and 0 socket contents: 3 into the inventory, 0 at your feet, 0
   with no place anywhere (freed)", the first four). Three perfect gems and a magic small charm (the reroll): a new
   magic charm in the cube, the gems and the old charm back, and the old charm's bonus is on the character screen
   at once (life, a resistance). Clear Sockets (Hel, a Scroll of Town Portal, an item with gems, runes or jewels in
   its sockets): the item in the cube with its sockets empty, the Hel, the scroll and everything that was in the
   sockets in the inventory ("... kept 2 ingredients and N socket contents ..."). An upgrade or the socketing
   recipe (Tal, Thul, a Perfect Topaz and a normal body armor): the armor changed in the cube, the runes and the gem
   back, no second armor. Fill the inventory and transmute: what does not fit lies at your feet ("... N at your
   feet"), and picks up as always. With the Uber keys: the red portal opens and the three keys come back. Save and
   Exit, load: the items that came back are there. Switch it off: a recipe uses up its ingredients again. The
   console: `cabbycodes cube on|off`, and the status line "cube: ingredients kept=1 (Clear Sockets' socket
   contents kept too); N transmutes kept M ingredients and K socket contents: ...". A switch greyed with a reason
   beside it, or a warning that begins "cube:" or "sites: the quest reward giver ..." / "sites: the cube's product
   routine ..." / "sites: Clear Sockets' ...", is a routine read wrong: send the log.
31. A superior item's kind (log: "sites: item generation: superior kind step 0x58B9E0 / item generation: superior kind
   fits the item 0x3D40D0" hits=1 each, "sites: superior kinds picked among the first 4 for a base that is thrown
   (ItemTypes +0x10) or has no durability (Items +0x122), else all of them", "hooks: superior kind test hooked at
   0x3D40D0"). Perfect rolls and All superior on; the loot filter switch off, or a filter that shows plain items,
   makes them easy to find. Every white weapon that drops reads "+15% Enhanced Damage" and "+3 to Attack Rating" (a
   bow, a crossbow, a throwing weapon and a Phase Blade too), every body armor, helm, shield, belt and pair of boots
   or gloves "+15% Enhanced Defense" and "Increase Maximum Durability 15%"; none has durability or attack rating
   alone. A wand, a dagger or another weapon with a top damage of 6 or less reads "+1 to Maximum Damage" in place of
   the percentage: the game's own. The first four are logged ("loot: perfect roll: superior item (class N, level L)
   takes kind 7 of the kinds 2 4 7 that go on it; the game's roll came to kind 4 first"; every one with `trace =
   true`); the kinds are 0 attack rating, 1 enhanced damage, 2 enhanced defense, 3 attack rating with enhanced
   damage, 4 durability, 5 attack rating with durability, 6 enhanced damage with durability, 7 enhanced defense with
   durability. The console's status reads "superior items (perfect rolls): N given the best kind ...". Vendors' superior
   stock likewise, after the shop's next restock. With All superior off the game's own superior drops (a few in a
   hundred) are the same. Perfect rolls off: the kinds vary again (an armor with durability alone, a weapon without
   enhanced damage). Save and Exit, load: the items are as they were. Items made before this are not changed. A warning
   "loot: item class N was to be superior of kind K ... and came out with ..." or "loot: the superior step asks of a
   kind ..." is a routine read wrong: send the log (after three the kind is the game's pick for the session, and the
   panel says so).
   The cube's Clear Sockets with this build (item 30): the log must now have "hooks: Clear Sockets' free of the socket
   contents hooked at 0x5270FA (...)" (until 2026-12-04 "hooks: socket contents free hooked at 0x48FA40") and no "not
   resolved" or "not hooked" for it; Hel, a Scroll of Town Portal and an item with gems,
   runes or jewels in its sockets give everything back, what was in the sockets too.
32. God mode (log: "sites: stat: may not go down (the no-damage switches) 0x2F2830 hits=1", "sites: the protected-stat
   test reads the players' no-damage switch 0x2AA6200 and the monsters' 0x2AA6201", "hooks: protected-stat test
   hooked at 0x2F2830", "hooks: god mode refuses every lowering of a player's life (the protected-stat test), and
   and takes the rest of a hit on you away"; with the log on). Should the game stop at once after the load with the log's
   last line the hook's, it is the hook: send d2rloader.log. Switch god mode on and stand in a pack somewhere hard
   (Hell, a terror zone): the life orb does not move at all, no freeze, chill, poison or stun lands, and the first
   four "god mode: a player's life was not lowered (asked by the stat writer at D2RCore.dll+0x..., your unit)" come
   ("no unit in rdi" from the writers at D2RCore.dll+0x3D9D1C or +0x3D9F53 means D2RCore keeps the unit elsewhere
   now: send the log). The
   character still flinches from hits (the game's own). Save and Exit, load again: the same in the second game.
   What used to kill: damage x100 with a melee character against Oblivion Knights (Chaos Sanctuary, River of Flame)
   until one casts Iron Maiden on you, or a Herald's thorns in a terrorized area in Hell: the orb stays where it
   is. Get poisoned with god mode off, switch it on: the green orb stays until the poison ends, and life does not
   go down. Blood Mana (succubi) with god mode on: casting costs no life. God mode does not refill: switched on at
   half life, life stays at half and recovers as usual (potions, regeneration). Battle Orders ending while god mode
   is on (or an item that gives life taken off): life comes down to the new top at once, "god mode: your life was
   above its top (N > M) and goes down to it", and no further, a hit in the same moment included. The console `cabbycodes` status reads "god=1 (N hits on
   you, M life losses refused)". Switch it off: hits hurt again at once. `cabbycodes perf` with god mode on in a
   fight: "server tick" costs what it did before (god mode does nothing there now).
33. Chronicle drops (log: "sites: Chronicle: a player's 0x347440 / Chronicle: an entry by kind and id 0x3D87D0 /
   Chronicle: the share of a kind found 0x3D8870" hits=1 each, "sites: Chronicle a player's at its data +0x220; set
   items' map +0x0, uniques' +0x20 (buckets +0x8, their count +0x0; an entry's next +0x0, its id +0x8); the uniques'
   list 0x2A9BDB0 ...", "settings: ... chronicle=0"). F7, Loot, tick "Only drop what the Chronicle still misses"
   (the loot filter switch off), then kill something: "chronicle: 317 of its 403 uniques and 61 of its 135 set items
   found (...); 86 and 74 missing" (Xeen's stash of 2026-09-30; the counts must be the game's Chronicle panel's), and
   under the switch "still to find: 86 of 403 uniques, 74 of 135 set items". Every monster and
   chest drops only unique and set items the Chronicle misses, or nothing ("loot: monster N drop: 3 dropped, 3 not
   missing from the Chronicle, 0 extra asked; 3 picked among what the Chronicle misses of treasure class '...' (...
   items in ... forms wanted; ...), 0 came out otherwise ..."): identify one, open the Chronicle panel: it is there,
   and "chronicle: now 85 uniques and 74 set items missing" comes with the next drop. A set piece that dropped does
   not drop again in the same game (Save and Exit, load: it can again until it is identified); a unique drops once a
   game as always. Twenty extra drops from a boss: twenty different missing items at most, then "... omitted - the
   treasure class has nothing (left) that the Chronicle misses". No gold, no potions, no bases; quest items still
   drop. Then tick the loot filter switch too (the grail filter, or one that shows gold and runes): both kinds come,
   "... N neither shown by the loot filter nor missing from the Chronicle ... picked among what the filter shows or
   the Chronicle misses ...". Open the loot filter editor: nothing is filtered while it is open. The console:
   `cabbycodes chronicle on|off`, and the status line "chronicle: only what it misses=1; it misses 86 of 403 uniques
   and 74 of 135 set items; N of them dropped this game". A warning that begins "chronicle:" (a list or a map that
   does not read as expected, counts the game does not keep) or "loot: item class ... (row R) and came out with ...
   (row S)" is a layout or a step read wrong: send the log.
34. Identify on pickup (log: "sites: item notice (the clients told where an item went) 0x535F60 / item picked up from
   the ground 0x471950 / item identified 0x46E8C0" hits=1 each, "sites: identify on pickup the pick-up's call of
   the notice of the item's new place at 0x471E69 (hooked: the call); the identify routine tests and sets item flag 0x10
   ...", "game: item
   handover bound (...), socket contents take-out bound, identify bound", "identify on pickup: bound (the pick-up's
   call of the item notice at 0x471E69; identified is item flag 0x10)", with the switch and the map's item switches off
   "hooks: the pick-up's item notice is hooked only once identify on pickup or the map's unique, set or rune items are
   switched on", "settings: ... autoid=0"). F7, Cheats, tick "Identify items on pickup" (under Infinite identify): at
   once "hooks: the pick-up's item notice hooked at 0x471E69 (the call; the routine at 0x535F60 is not hooked)" and
   "hooks: the pick-up's item notice is hooked now that identify on pickup is on (it stays until the game is closed)".
   Kill until magic, rare, set and unique items drop (on the ground they show their bases' names, as in the game). Pick one up: in the inventory
   it is identified at once, its tooltip has its properties, no scroll used ("identify on pickup: item class N
   (quality Q) identified as it was picked up into the inventory", the first four). A unique or set item the
   Chronicle misses: it is in the Chronicle panel at once. A magic small charm: its bonus is on the character screen
   at once. Fill the inventory, then click a magic item on the ground: it comes on the cursor already identified
   ("... onto the cursor"); put it in the stash: its properties are there. A Sorceress's Telekinesis on an item:
   identified as it comes to the inventory. Rings, amulets, jewels, a rare from a chest: all the same; gold, potions,
   runes, white items come as always. Items already in the inventory or the stash stay unidentified (a scroll or Cain
   as always). Save and Exit, load: the items picked up are identified. Switch it off: items come unidentified again.
   The console: `cabbycodes autoid on|off`, and the status line "identify on pickup: autoid=1; N items identified as
   they were picked up (M of them onto the cursor)". The switch greyed with a reason beside it, a warning "identify on
   pickup: the game's identify left item class ... unidentified", or one that begins "sites: ... items are not
   identified as they are picked up", is a routine read wrong: send the log. Should the game stop at a pick-up, send
   d2rloader.log.
35. Passive mercenary and minions (log: "sites: AI: a monster's AI tick (dispatcher) 0x4A2A00 / AI: is the other unit an
   enemy 0x492790 / AI: the enemy test's two entry stubs 0x48E460 / AI: enemy check of the unit searches 0x597710 / AI:
   the kind of the target kept on a monster 0x544A00" hits=1 each, "sites: enemy test its two entry stubs jump to it,
   and the AI's own two enemy checks end in a jump to the first", "passive pets: bound (the AI dispatcher 0x4A2A00, the
   enemy test 0x492790, the kept target's getter 0x544A00)", "hooks: enemy test hooked at 0x492790", "hooks: kept target
   hooked at 0x544A00", "hooks: AI dispatcher hooked at 0x4A2A00", "settings: ... passivemerc=0 passiveminions=0").
   Should the game stop at once after the load with the log's last line one of these, send d2rloader.log. F7, Cheats:
   tick "Passive mercenary" (and "Invincible mercenary", or it dies doing nothing) and walk into a pack: the mercenary
   follows you and attacks nothing, not even what hits it or you ("passive mercenary: your mercenary (monster class N)
   had an enemy to take on and left it (K enemy tests answered no in its AI tick)", the first four). An Act 2
   mercenary's aura still works (Holy Freeze still slows the pack, Might still shows on you). Untick it: it fights again
   within a moment. "Passive minions" with a summoner: a Necromancer's skeletons, mages, golems and revives, a Druid's
   ravens, wolves, bear and vines, an Amazon's Valkyrie, an Assassin's shadows, a Warlock's demons all follow you and
   fight nothing; a Fire Golem's Holy Fire still burns what comes near; a Carrion Vine still eats corpses and heals you;
   a Sorceress's hydra and an Assassin's traps do nothing while it is on. With a Warlock, tick it while the demons are
   fighting: each one stops ("passive minions: your minion (monster class N) left aside the target kept on it (kind 2)"
   once a demon). Hostile monsters still attack you and your pets. Your own skills and curses work as always. The two
   switches are separate: the mercenary passive and the minions fighting, and the other way round. Save and Exit, load:
   both as they were. The console: `cabbycodes passivemerc on|off`, `passiveminions on|off`, and the status line
   "passive pets: passivemerc=1 passiveminions=0; N AI ticks of your pets kept passive, M of them with an enemy to take
   on (K enemy tests answered no, J kept targets left aside)". A switch greyed with a reason beside it, or a warning
   that begins "sites: ... your mercenary and minions cannot be made passive", is a routine read wrong: send the log.
36. Permanent revives (log: "sites: monster mod: killself's timer (a revive's end) 0x4A1D20 / pets: which of its owner's
   pet lists a unit is in 0x4FF3B0" hits=1 each, "sites: permanent revives the killself timer kills a player's pet with
   the pet removal 0x4FFD30, which asks the pet lookup first", "game: ... identify bound, pet lookup bound", "permanent
   revives: bound (the killself timer 0x4A1D20, its pet removal 0x4FFD30, the pet lookup 0x4FF3B0)", "hooks: killself
   timer hooked at 0x4A1D20", "settings: ... revives=0", in a game "permanent revives: bank 3: Revive (skill 95) keeps
   its revives as pet type 6"). Should the game stop when a revive's time is up, send d2rloader.log. With a
   Necromancer that has Revive: F7, Cheats, tick "Permanent revives" (under Passive minions; "Invincible minions"
   keeps them alive through a long test). Revive a few monsters and play on past 3 minutes: they stay ("permanent
   revives: your revive (monster class N) came to the end of its time and stays until it dies", the first four). Untick
   it and revive one more: that one falls after its 3 minutes, the ones kept before stay. Take a waypoint into another
   act: they come along and stay. Switch Invincible minions off and let one be killed: it dies as always. At the limit
   (one revive a skill level) a new revive makes the oldest fall, as in the game. An Amazon's Decoy and a monster
   Tomb Reaver or Faith reanimates end as always. Save and Exit, load: the switch is as it was (pets are never kept
   between games). The console: `cabbycodes revives on|off`, and the status line "permanent revives: revives=1; N
   revives of yours stayed past their time". A switch greyed with a reason beside it, or a warning that begins
   "sites: ... revives time out as the game has them" or "permanent revives:", is a routine or a table read wrong:
   send the log.
37. Landmarks on the map (log: "sites: automap: draw one unit (marker and name) 0xD76E0 hits=1", "sites: map: landmarks,
   named enemies waypoint tiles: the per-tile add 0xD5160 onto a layer's +0x8, the tile lookup's records 0x2A9A8C8 (...);
   object icons: the list insert 0xD1460 onto a layer's +0x58, an Objects row's cell +0x164, the stash (class 267) in
   acts 3..4, the sewer stairs (class 366) in mode 2, the Arcane waypoint (class 402) in level 74; a room's preset
   units; the unit draw's transform 0xD4910, marker 0xD6DB0, name 0xD6B20 (an NPC's color 4), unit name 0x9A1B0", "game:
   on the map: a tile's add bound, a cell's insert bound, the unit draw's transform, marker and name bound", "map:
   landmarks ready (waypoint tiles yes, object icons yes), named enemies ready", in a game "map: bank 3: 148 object
   classes with an icon (the waypoints' 307), 66 super uniques (the first "Bishibosh"), 23 bosses (Andariel, ...)",
   "settings: ... landmarks=0"). Reveal the map off, Landmarks on the map on (F7, Display), a new game in Act 1: as you
   enter the Blood Moor and then the Cold Plains, the automap shows the area's waypoint and its shrines and wells at
   once, far from you, on an otherwise black map ("landmarks: level 3 (layer 0, act 1): N object icons on the map (N
   new), M waypoint tiles put on"). Walk to one: when it comes on screen nothing changes (no second icon beside it).
   In the Stony Field the Cairn Stones show, in the Dark Wood the Inifuss tree, in the Forgotten Tower its tome, in the
   Arcane Sanctuary the portals and the waypoint, Act 5's waypoints too (objects there: "... (no waypoint of this
   kind of area is a floor tile)"). A dungeon (the Den of Evil, a cave, the Catacombs): its waypoint at once; its
   random shrines and wells still appear as you come near (the game makes them then), and so do most shrines and wells
   of Act 3's jungle, Kurast and Travincal and of Acts 4 and 5 (2026-10-02: "I just saw a shrine pop up after getting
   close that wasn't already shown", then "the one that didn't show was indoor in durance of hate, and it was a health
   shrine": the Durance's levels 100 .. 102 name group 61, five shrines at 20 each (MephistoShrine1 .. 3 magic, 4 mana,
   5 (206) health: Objects Parm0 3 / 2 / 1) at ObjPrb 25 a room, and of its 58 room files (lvlprest's "Act 3 -
   Mephisto ...", read from CASC) only MephNSE2.ds1 places a shrine itself, a MephistoShrine5: that one is the
   layout's and shows at once). On Durance Level 3 the Hellgate's icon (342, cell 339) is on the map at once. With Reveal the map on as well:
   the whole area plus the shrines and the rest at once. Save and Exit, load: the icons are still there (saved with
   the map). The console: `cabbycodes landmarks on|off` and the status line "map: landmarks=1, this game N areas, N
   object icons and M waypoint tiles put on; ...". A switch greyed with a reason, or a warning that begins "sites: the
   automap's reveal of a room does not put ...", "sites: CreateActiveRoom does not keep a room's preset units ..." or
   "map:", is a routine or a table read wrong: send the log. Should the game stop as you enter an area with the switch
   on, send d2rloader.log. With this build (the room's own preset list, log "sites: map: area names at exits a built
   room's own preset units at +0x98; ..."): in the Flayer Dungeon Level 3 Khalim's Brain chest (the sparkle chest
   icon) is on the map as you enter; in Act 3's Sewers Level 1 the lever's icon and the stairs down (closed until the
   lever is pulled) at once; Khalim's Heart chest in Level 2, Khalim's Eye chest in the Spider Cavern, the Horadric
   Cube's and Scroll's chests, the Staff of Kings' chest likewise. The "landmarks: level N ..." lines count more icons
   in dungeons than before.
38. Named enemies on the map (log: as item 37, "hooks: automap's marker decision hooked at 0xD78F0", "settings: ...
   enemies=0"). F7, Display, tick "Named enemies on the map", open the automap (Tab) or have the minimap on. In the Cold
   Plains a red cross with "Bishibosh" marks his camp as soon as you enter ("named enemies: level 3 (layer 0): 1 spawn
   spot - Bishibosh"), far away. Walk up: as he comes near the cross follows him ("named enemies: Bishibosh (monster
   class 58, kind 0xA) drawn on the map"), one cross, not two. Walk away without killing him: his cross stays where he
   was last seen, however far you go (zoom the map out, or go to the next area of the same map). Kill him: his cross
   goes and does not come back in this game ("named enemies: Bishibosh (level 3) seen dead - its mark is let go for
   this game"); a new game marks it again. Read ahead (log: "sites: client: a monster named (its naming mods) 0x1DE620
   hits=1", "sites: monster names a monster's name seed at its data +0x18, its mods at +0x20, its super unique row at
   +0x2A; a Herald "HeraldName" N by stat 367 ...", "landmarks: ...; named enemies are read from the server's side as an
   area is entered ..."): entering an area, within a second or two every random unique (a gold name), champion pack (the
   monster's name once, in blue: "Ghostly Fallen", "Berserker ..."), super unique and boss of the whole area has its red
   cross and name, however far ("named enemies: level N: R rooms built ahead for the game to fill ..., K monsters in the
   area, J of them named", then "named enemies: level N (layer L): J named enemies of the server's on the map (J new, 0
   gone)"). Walk to one: the name is the hover's (no warning "... was marked ahead as ..."; one is a name worked out
   wrong: send the log); its minions get nothing. Kill one and leave: its cross goes; come back: the area's others are
   still marked ("named enemies: level N entered again: ..."). A terror zone's Heralds as they come with kills (the
   area read again as you enter it). Not ahead: the Chaos Sanctuary's seal bosses and Diablo, Baal's waves (made at
   their event). Andariel's, Duriel's, the Summoner's, Izual's, the Countess's, Pindleskin's,
   Nihlathak's and the Ancients' spawn spots are marked when you enter their areas; in a terror zone a Herald gets a
   cross. Town folk keep the game's own white crosses, your mercenary and summons theirs (no red ones). The names are
   drawn even with the game's own automap names option off. Switch it off: the crosses go at once. The console:
   `cabbycodes enemies on|off` and the status line "map: ...; enemies=1 (Named enemies only, names on), N spawn spots read, A named enemies read ahead
   from the server (0 names worked out otherwise than the client's), M drawn by the client (J marks on the map now), K
   marks let go as their monster died". `cabbycodes perf` with the automap open in a fight: "automap unit (each)"
   well under a microsecond. Should the game stop when the automap opens, send d2rloader.log.
   The picker and the names (2026-11-03; the row reads "Enemies on the map", log "settings: ... enemies=1/named/names=1"):
   Every enemy is a red dot of one size, a named one's ringed in orange ("map: the icons for unique, set and rune items
   and the enemies' dot loaded (... enemy loaded, named loaded)"); in legacy graphics (G) red crosses of one size. Use
   the full-screen automap (Options, Automap Mode): the mini map draws only inside its box. Which enemies: All enemies -
   entering an area, every monster that fights you has a dot, far ones too, minions included, none with a name; the
   named ones keep their ring and name. Switch to All enemies while standing in an area read with Named enemies only:
   within a second or two the whole area's other enemies come ("named enemies: level N: R rooms built ahead ... - read
   in full again, a switch asking for more than its last full read; K monsters in the area, J of them named", then
   "named enemies: level N (layer L): J named enemies and P other enemies of the server's on the map ..."). Untick
   "Names of named enemies", tick it again, or change any other switch: the far dots stay ("... K kept where the server
   has let their rooms go"). Kill some and leave: their dots go; come back: the rest are where they were. No dot in a
   town at all (Act 1's chickens and cows, Act 2's bugs, your mercenary, Harrogath's barbarians), none on critters in the
   wild (Act 3's snakes and parrots, rats, birds), traps, the Council's hydras or your pets. The console: `cabbycodes enemytier
   named|all`, `enemynames on|off`; the status line ends "N other enemies on the map".
39. Area names at exits (log: "sites: collision: a subtile's flags in its room's map 0x366250 / DRLG: a warp tile's preset
   unit 0x3F4670" hits=1 each, "sites: map: area names at exits a built room's own preset units at +0x98; its near
   rooms at +0x10, its warp links at +0x78 (a warp's id at +0x2C, its tile's preset unit of type 5), an ActiveRoom's
   collision map at +0x38", "map: landmarks ready (...), named enemies ready, area names at exits ready", in a game
   "map: bank 3: ... 138 levels (137 named: level 2 "Blood Moor")", "settings: ... exits=0"). F7, Display, tick "Area
   names at exits", open the automap (Tab) or have the minimap on. Rogue Encampment: "Blood Moor" at the camp's gate.
   Blood Moor: "Rogue Encampment" by the gate, "Cold Plains" at the opening into it, "Den of Evil" on the cave's
   entrance ("exits: level 2 (layer 0): 3 exits - Den of Evil (a warp), Rogue Encampment (an opening of N subtiles),
   Cold Plains (an opening of M subtiles)"). Walk into the Cold Plains: Blood Moor's names go, the Cold Plains' come:
   "Blood Moor" on this side of the same opening, "Stony Field", "Burial Grounds", "Cave Level 1". Inside the Den of
   Evil: "Blood Moor" at the way out. A dungeon (the Catacombs, the Act 2 sewers, the Durance of Hate): the stairs
   down and up named. Act 2: Lut Gholein's trap door "Sewers Level 1" and the palace's "Harem Level 1"; the Canyon of
   the Magi's seven "Tal Rasha's Tomb". Act 3's jungle borders, Act 4's, Act 5's outdoor areas the same way as Act 1's.
   Without Reveal the map the names stand on the black map where the exits are. Act 3's Sewers Level 1 names no way
   down (the stairs the lever opens: Landmarks on the map shows them). The console: `cabbycodes exits on|off`, and in
   the status line "exits=1, N areas, W warps and B openings named (E on the map now)". To send: a name in the wrong
   place, an opening named where nothing can be crossed, or one missing; a warning "exits: level N: R built rooms have
   no collision map where their place says" or "sites: a built room is not linked to the areas next to it ...". Should
   the game stop as you enter an area with the switch on, send d2rloader.log.
40. Rolled shrines on the map (log: "sites: server: fill the rooms built since (each frame) 0x408670 hits=1", "sites: rooms
   filled ahead the fill pass fills each room of an act's list whose state +0x54 lacks 0x1; a room's units from +0xA8,
   the next +0x160", "landmarks: the shrines the game rolls are put on the map ahead (...)", in a game "map: bank 3: ...
   (137 named: level 2 "Blood Moor"; 95 roll objects with an icon as their rooms are filled)"). Landmarks on the map
   on (Reveal the map off makes it easiest to see). Walk into the Durance of Hate Level 1: within a second or two its
   shrines are on the map, far from you ("landmarks: level 100: N rooms built ahead for the game to fill (M were built
   already, 0 could not be), filled in T ms; K objects in the area, J with an icon handed to the map", then "landmarks:
   level 100: J objects the game rolled as it filled the area's rooms on the map (J new)"). Walk to one: it is there,
   and taking it works as always (a health shrine heals). The same in Level 2, Act 3's jungle and Kurast, Travincal,
   Act 4's areas, Act 5's (its outdoor waypoints too), the dungeons of every act. With Named enemies on the map off,
   Act 1's and Act 2's outdoor areas and the towns: no such line (nothing they roll has an icon); with it on, every
   area but a town is filled for it (the line begins "named enemies:" where no landmark is rolled). The monsters are where the game put them; the fight goes as
   always. No hitch on entering an area (`cabbycodes perf` while entering: "rooms built ahead" a few ms at the most in
   a frame). The console's status line "map: landmarks=1, ..., N areas filled ahead (R rooms built for the game to
   fill) and K of the objects it rolled put on". A warning "sites: the game's room fill pass is not made the way
   expected" means the rolled shrines appear as the game shows them: send the log. Should the game stop as you enter
   an area, send d2rloader.log.
41. Ignore item requirements (log: "sites: item: can a unit use it (its requirements) 0x36BC50 / client: can the mercenary
   wear an item 0x159D20 / pets: a player's pet of a type (its mercenary) 0x4FF1A0" hits=1 each, "sites: ignore item
   requirements past level, strength and dexterity: item flag 0x10, a tome (type 18) its stat 70, the restricted
   sockets 0x376110, ...; the items worked out again 0x470C90", "game: item requirements: the restricted-socket test
   bound, a player's mercenary bound, the items worked out again bound", "ignore item requirements: bound (... your
   gear worked out again at a switch: yes)", "ignore item requirements: your mercenary too (...)", "hooks: item
   requirement test hooked at 0x36BC50", "settings: ... requirements=0/0"). Should the game stop at once after the
   load with the log's last line the hook's, send d2rloader.log. A new character (level 1, no points spent) or a low
   one carrying a high item of its class's (a rare weapon with Required Level 40 and Strength 100, an elite helm, a
   runeword armor): its tooltip's requirement lines are red, its inventory cell red. F7, Cheats, tick "Ignore item
   requirements": at once the lines are white and the cell is not red. Put it on: it goes on (no "I can't use this
   yet"), and the character screen shows what it gives (damage, defense, its bonuses; an amulet's +skills on the skill
   tree) ("ignore item requirements: item class N (item level L) is usable by your character, though its level,
   strength requirements are not met", the first four). A charm whose level you do not have (a grand charm,
   Annihilus, a Torch): its bonuses count. Another class's item (an orb for a Barbarian, a claw for a Sorceress) and an
   unidentified item: refused, as in the game. Untick it with the item on: it stays on, its cell turns red and its
   bonuses leave the character screen at once ("ignore item requirements: off for your character - what it wears and
   carries worked out again"); tick it: back at once ("... on ..."). Save and Exit, load with it on: what is worn
   counts from the start; load with it off: worn, red and giving nothing (the game's own). The mercenary: tick
   "Ignore item requirements (mercenary)" with a low-level one and give it a weapon or armor it cannot use (level,
   strength, dexterity): it takes it, and the mercenary's screen counts it. An Act 1 Rogue takes an Amazon bow, an Act
   5 Barbarian a Barbarian helm, as in the game; an Act 2 mercenary still refuses a class item. Untick: its gear stays,
   what it cannot use gives nothing ("ignore item requirements: on/off for your mercenary (monster class N) - what it
   wears worked out again"; without one: "... none is with you now ..."). The console: `cabbycodes requirements
   on|off`, `mercrequirements on|off`, and the status line "item requirements: requirements=1 mercrequirements=0; a
   no turned into a yes N times for you and M for your mercenary, the gear worked out again K times". A switch greyed
   with a reason, or a warning that begins "sites: the requirement test is not made the way expected" or "sites:
   ... your mercenary's item requirements cannot be ignored", is a routine read wrong: send the log.
42. No enemy immunities and no enemy affixes (log: "sites: damage: a hit's resistance for one damage type 0x4523E0 /
   damage: the defender's resistance as a hit takes it 0x44F6D0 / monster mod: one added to a monster 0x4995E0" hits=1
   each, "sites: enemy immunities a hit's resistance step hands the defender's resistance to the hooked routine
   first", "enemy immunities: bound (...)", "enemy affixes: bound (...)", "hooks: resistance of a hit hooked at
   0x44F6D0", "hooks: monster mod add hooked at 0x4995E0", "hooks: monster mod test hooked at 0x4A1E50", "hooks:
   monster mods run hooked at 0x49E860", "hooks: client's mod loop hooked at 0x1DF980", "sites: enemy affixes a
   monster's 9 mods at its data +0x20; their makers a pointer a mod at 0x2395FE0; the client's handlers at 0x235AE80",
   "enemy immunities: the hover lists none for enemies (...)", no warning "enemy affixes: mod 13 has a maker of its
   own", "settings: ... noimmunities=0 noaffixes=0"). Should the game
   stop at once after the load with the log's last line one of these, send d2rloader.log.
   Immunities: Hell, a cold or fire immune pack (the Ancient Tunnels' fire immunes, the Frozen River's cold immunes, a
   Stone Skin unique for physical). F7, Cheats, tick "No enemy immunities" (under Permanent revives): your spell of
   that element hurts them fully, as on a monster with no resistance ("enemy immunities: monster class N's resistance
   R (stat S, base B) counted as 0, not R", the first four); a cold immune is chilled and frozen by cold, a poison
   immune turns green; with -enemy resistance (Facets, Infinity's Conviction) they take more still. Monsters below 100
   take what they always took. The hover bar lists no "Immune to ..." for them ("enemy immunities: monster class N's
   immunities taken off the client's copy (damage D, magic M, fire F, ...; each of 100 or more now 0) - the hover lists
   none", the first four); Venom Lords in the River of Flame read no fire immunity. Monsters already on screen when you
   tick it keep their line until they leave and come back. Untick it: immune again at once (the hover again for
   monsters that come into view). Your mercenary and summons keep their own resistances.
   Affixes: tick "No enemy affixes", then enter a new area (or Save and Exit and load): unique monsters' names have no
   line of affixes under them on the hover bar (no Extra Strong, Cold Enchanted, Aura Enchanted ...), they do not
   teleport, shoot multiple missiles, burn mana, explode in frost or curse you; their minions the same; super uniques
   too (Bishibosh without Magic Resistant and Fire Enchanted, Rakanishu without Lightning Enchanted and Extra Fast,
   Pindleskin without Fire Enchanted, and without the extra ones Nightmare and Hell roll); champions are still
   "Ghostly", "Berserker" ... ("enemy affixes: bank 3 MonUMod: 45 mods; 13 affixes the game rolls for uniques (mods 5
   6 7 8 9 17 18 25 26 27 28 29 30)", then "enemy affixes: monster class N may take no affix (a roller asked about affix
   M first)" for
   random uniques and "enemy affixes: monster class N (kind 0xA) had K affixes written in (mods ...) - taken out
   before their makers run; mod 13, which does nothing, kept in their place ..." for super uniques, "... was rolled no
   affix - mod 13, which does nothing, kept in its list ..." for random uniques, the first four of each).
   Every unique the named-enemies map marks is there when you walk up, with its gold name ("Venom Lord the Cold" style,
   or a super unique's own), and the hover shows the name with no affix line under it; its minions are with it (as
   plain monsters: the client is not told they are minions, as their boss's list had no affix to copy).
   Monsters already made keep theirs. A Herald in a terrorized area: no affixes either. A Necromancer's revives, a
   Druid's spirits, an Assassin's shadows work as always. Untick it: monsters made from then on have affixes again.
   The console: `cabbycodes noimmunities on|off`, `noaffixes on|off`, and the status line "enemies: noimmunities=1
   noaffixes=1; N hits went through an immunity (K monsters' immunities off the hover), R monsters rolled no affix, M
   affixes taken out or not added (J monsters kept mod 13 so the client still sees what they are)". A switch greyed
   with a reason, or a warning that
   begins "sites: a hit's resistance step ..." or "enemy affixes: the MonUMod rows ...", is a routine or a table read
   wrong: send the log.
43. ReShade (log: "overlay: dxgi.dll ... (<game>\dxgi.dll), d3d12.dll ... (C:\WINDOWS\SYSTEM32\d3d12.dll)", "overlay: the
   game's dxgi.dll is not the system's but ReShade X.Y.Z - it stands between the game and DXGI", "overlay: ReShade X.Y.Z
   hands out the objects it wraps - the panel's hooks are on the system's swap chain beneath it, and the panel is drawn
   after its work on each frame" (ReShade 6.6 and later; before: "overlay: the swap chain class hooked is ReShade X.Y.Z's
   own - the panel is drawn before its work on each frame ..."), "overlay: a D3D12 swap chain was made
   (CreateSwapChainForHwnd): ...", "overlay: the game presents through swap chain ... seen as it was made", "dx12: panel
   renderer ready"). ReShade installed with its own installer for D2R.exe (DirectX 10/11/12: dxgi.dll and ReShade.ini
   in the game folder, beside D2RLoader.exe); under Proton the launch needs WINEDLLOVERRIDES="dxgi=n,b". Start through
   D2RLoader: ReShade's banner at the top as the game starts, Home opens its overlay and its effects show. F7 shows the
   panel, and the health bars come in a fight, both on top of ReShade's effects (6.6 and later: an effect that changes
   the colours, a LUT or a sharpen, leaves the panel's alone); ReShade.log beside dxgi.dll has "Redirecting
   IDXGIFactory2::CreateSwapChainForHwnd" for the game's window and "Recreated runtime environment". Resize the window
   or switch fullscreen: both go on. Without ReShade (dxgi.dll taken out of the game folder): as before, "overlay:
   dxgi.dll ... (C:\WINDOWS\SYSTEM32\dxgi.dll)" and no ReShade line.
44. RTSS and other overlays that take DXGI's Present (log: "sites: renderer: the game's present
   (pm_dxgi::Instance::Present) 0x109F4C0 hits=1", "hooks: the game's present routine hooked at 0x109F4C0"). With RTSS
   (MSI Afterburner's on-screen display) running and its overlay on for D2RLoader.exe: start the game, load a
   character, press Esc or F7: the panel shows, with RTSS's on-screen display over it, and the health bars come in a
   fight. The log has, once at the menu, "overlay: the game's frames go to DXGI past the panel's Present hooks (8 in a
   row; Present's entry ...: it jumps to ..., then RTSSHooks64.dll+... (not the panel's hook)) - the panel is drawn
   from the game's present routine", and F7's line ends "...; the game's present routine N, M of them drawn there)".
   Close RTSS (or give D2RLoader.exe "Application detection level: None" in it) while playing: "overlay: presents come
   through the panel's Present hooks again - they draw the panel", and the panel stays. Without RTSS no such line
   (the Present hooks draw), and with ReShade 6.6 or later neither (item 43).
45. Chests and items on the map (log: "sites: automap: draw a layer's list of cells 0xD6F10 / automap: tilesets and the
   crosses' sprite set up 0xD6920" hits=1 each, "sites: map: chests and items the sprite draw 0x858510, the loader
   0x858990; ...", "map: 3 of 3 icon files registered with the loader (...)", "map: chests ready, unique, set and rune
   items ready", in a game "map: bank 3: 587 object classes - 2 super chests, 6 quest chests, 46 other chests, 126 other
   objects that open for loot (the chest icons: cell 319, the sparkle chest 318); ... 33 of them runes", and once an
   item switch is on "map: the icons for unique, set and rune items loaded by the game's sprite loader (unique loaded,
   set loaded, rune loaded)"). F7, Display: tick "Chests on the map" (Which chests: All chests) and open the automap
   in its full-screen mode (Options, Automap Mode: the mini map shows only the part of the map around you, and a chest
   outside its box is not on it). Entering an area outside town: within a second or two every closed chest of the area
   has the automap's coin chest icon, far ones too ("chests: level N: R rooms built ahead for the game to fill (M were
   built already, F could not be), filled in T ms; K objects that open for loot (S super chests)": R the area's rooms
   less the few built for you, F 0, no "some not filled in time"), the Horadric and Khalim chests the sparkle chest; open
   one: its icon goes ("chests: object class N (level L) seen opened - its icon goes"). Lower Kurast: the super chests
   (the slums' layout slums16x16_1 places three side by side; the Bazaar's and Upper Kurast's layouts one here and there) with the sparkle
   chest, S 1 or more in their areas' lines. Open a chest, an urn or a body: its icon goes within a moment ("chests: level
   N: an object opened (it dropped) - the area's K objects that open for loot read again from the server", then
   "chests: object class C (level N) seen opened - its icon goes"); a chest far from where you entered, walked to after
   some seconds, the same (until 2026-11-03 its icon stayed: the server makes such a chest again with another id). Tick
   "Chests on the map" while standing in an area read before for the enemies: within a second or two every chest of the
   whole area has its icon ("chests: level N: ... - read in full again ..."), not only the near ones. Which chests: Super chests only - only those stay, Lower Kurast's among them
   (until this build none showed there); Everything openable - also urns, jars, bodies, logs, rock piles, racks as a grey
   chest, and (from 2026-11-03) Act 3's stashes: Lower Kurast's huts, the Bazaar, Upper Kurast, the Causeway, the
   jungle, Travincal, the Act 3 dungeons and sewers each have some, far ones too; open one: its icon goes as its loot
   comes out a moment after the click ("chests: level N: an object opened (it dropped) - ..."). The bookshelves of the
   Barracks and the Jail (Act 1) and Wirt's body in Tristram the same: open one, the icon goes within a moment (it
   drops a tome or a scroll, Wirt his leg and gold; the same "an object opened (it dropped)" line, the first four), and
   so does an armor stand's or a weapon rack's (until this build theirs stayed until the area was entered again).
   What the game throws away (from the later build of 2026-11-03; log at the game's start "map: bank 3: what the game
   throws away as it lets a room go - 1 classes that open for loot have no Restore (Barrel3), and 7 of 138 levels keep
   no object ..."): Everything openable, walk into the Bloody Foothills (then the Frigid Highlands, the Arreat Plateau):
   the area's line ends "K objects that open for loot (S super chests; F more the game throws away as it lets their
   rooms go, drawn only while near you)", F a handful; every grey chest far away is there when you walk up (until this
   build some were not: the barrels the game had thrown away). The barrels near you have their grey chest while you are
   near ("chests: object class 419 (level 110) is one the game throws away as it lets its room go (its class has no
   Restore) - its icon is drawn only while it is near you"), and it goes as you walk on. The console's status: "F the
   game throws away as it lets their rooms go (K near you, drawn now)". A line "chests: object class N (level L) is no
   longer where the server's read of its room looks - its icon goes" names another object the game let go of: send it.
   The icon stands where the object stands (compare with a quest chest's own icon under Landmarks). Should chests
   still come only as you get near on the full-screen map, the area's "chests: level N:" line says why: send it. Tick "Unique items on the map", "Set items on the map", "Runes on the map": kill until
   such items drop (a terror zone, Hell): each has its icon - a gold star, a green gem, an orange rune stone - and keeps
   it when you walk away and come back ("items: level N (a drop): K unique, set and rune items on the ground ..."); pick
   one up: its icon goes ("items: an item (level N) picked up - its icon goes"). In legacy graphics (the G key) the items
   are crosses in gold, green and orange. Switch any of them off: its icons go at once. The console: `cabbycodes chests
   on|off`, `chesttier super|chests|openable`, `uniques on|off`, `sets on|off`, `runes on|off`, and the status line
   "map: chests=1 (All chests), N known in this game ..., their icons loaded". A warning that begins "sites: the automap's
   sprites are not drawn the way expected" (the four switches greyed), "map: the game's sprite loader did not load the
   plugin's icons" (items as crosses) or "chests: object class N (level L) has the sparkle byte" (super chests by class
   alone), or a chest icon that stands off its chest: send the log. Save and Exit, then close the game from the menu:
   "map: the map's icons let go as the game ended or its window closed (5 sprites; ...)", and d2rloader.log has no "s_loadedSpriteAssetPool"
   or "!m_allocCount" box (the s_StatsPool box and the four object-pool ones are the game's own). The same when the
   game's window is closed in the middle of a game (its close box, Alt+F4): the run of 2026-11-03 ended so, with both
   boxes; they are let go as the window closes now.
46. Alongside other plugins' hooks (D2R Reimagined 3.1.0's loader edition; or Pyre's loot filter alone, its
   `pyre-lootfilter.dll` in d2rloader/plugins). Without them, nothing changes: "sites: N of 134 routines resolved
   exactly once, 0 of them behind another plugin's hook", "sites: automap: which marker and name a unit gets 0xD78F0
   hits=1", "hooks: automap's marker decision hooked at 0xD78F0", and every map switch works as in items 37, 38, 39 and
   45 (your own cross is now drawn over the plugin's icons, where it was under them). With them: "sites: automap: draw
   one unit (marker and name) its entry is another plugin's hook (a jump to pyre-lootfilter.dll+0x...): read and called
   through it, never hooked here", with Controller QOL Updates the same for "Show Items key: press" and "... release",
   "... 3 of them behind another plugin's hook", and no NOT FOUND for them. Enemies on the map, Area names at exits,
   Chests and the unique, set and rune items are not greyed and draw as without Reimagined; Pyre's own minimap icons
   (its filter.json's minimapIcon rules) show beside them, and pyre-lootfilter's log has no "Automap hook refused".
   Show Items is kept between games (item 11) next to Controller QOL. Gem Bag: Reimagined's Gem Bag withdraws and
   deposits with Identify on pickup and the three map item switches off; switch one on: "hooks: the pick-up's item
   notice is hooked now that ... is on (it stays until the game is closed)", the switch works, and the bag still
   withdraws and deposits (from 2026-12-04, item 51; before it, it refused until the game was closed).
47. Auto potions (log at start: "sites: server: the client's use-item request (0x26) 0x4F40C0 hits=1", "... inventory:
   the item in a belt slot 0x388390 hits=1", "... client: a sound played 0x1A0780 hits=1", "... Items row calc evaluator
   0x3B4880 hits=1", "sites: auto potions the data tables 0x2A9A580, a bank's calc code at +0x228, the game's frame at
   +0x170", "game: auto potions: the use request bound ..., the drink sound bound", "hooks: auto potions drink through
   the game's use request (the tick, and against a lethal hit the damage hook: before a melee hit lands, at any other's
   end)"; in a game with a switch on:
   a line a bank (1 .. 3) like "auto potions: bank 3: 5 healing, 5 mana and 2 rejuvenation potions among N Items rows
   (the healing stream state 100 stat 74, the mana stream state 106 stat 26); class percents life
   150/100/100/150/200/100/150/150, mana 150/200/200/150/100/200/150/200"). Healing potions in the belt, tick "Drink healing potions" (When it fits): the
   panel says "N in reach; the best gives you X life". Take damage until you miss X life: one is drunk at once, with the
   drink sound, and the potions above it slide down as for a key press ("auto potions: drank a healing potion (row R,
   belt slot S) for you: life A of B with 0 to come, the potion's X; life ... healing to come 0 -> X"). Keep taking
   damage while it heals: no second one until the first is over (every drink line says "with 0 to come"), then one
   once the room left holds a whole potion; near the top none is drunk. "Below a percent" (50) and "Below a number":
   none above the line, one as life falls below it, and however far below, no second until the first is over: set the
   line to 90 % with small potions and take a big hit - one potion, not the belt (the report of 2026-11-09). The bank
   line is followed by "auto potions: bank N's potions (amount over frames; ...): healing 30/192 60/160 100/171
   180/192 320/256; mana 20/128 ...; rejuvenation 35%/35% 100%/100%", and no "... shows no stream where what is still
   to come is read" warning comes (it would mean the read misses the stream on that game build: send the log). "Drink mana potions": cast until mana is low, likewise.
   "Rejuvenation before a lethal hit" with rejuvenations in the belt: a melee hit that would kill you (Hell, a boss)
   leaves you alive with the life the rejuvenation brought less the hit ("auto potions: drank a rejuvenation potion ...
   a hit of D would kill you at L life"); a missile or spell that would kill: "auto potions: a kill taken away at the
   hit's end: the rejuvenation as if drunk before the hit of D, life L (it brought B)". A hit no rejuvenation is enough
   against: none is drunk ("... and no rejuvenation in reach is enough against it"), and you die as always (or Exit
   before death leaves). "Also below 30 %": a rejuvenation as life falls below 30 %, the smallest that brings it back
   above. "Potions for your mercenary" (50 %): the mercenary hurt below half gets a healing potion from your belt ("...
   for your mercenary: its life ..."), a rejuvenation when no healing potion is left. With no healing potion in the belt
   and some in the inventory, "Also from the inventory" drinks those ("inventory at X,Y"); off, none ("... none is in the
   belt"). An item on the cursor: nothing is drunk, the panel says why; in town nothing is drunk. With Infinite potions
   the potion stays ("(the potion stays: Infinite potions)"). Save and Exit, load: the switches, pickers and lines are as
   they were (cabbycodes.toml's auto_* keys). The console: `cabbycodes autoheal|automana|autorejuv|automerc on|off`, and
   the status line "auto potions: healing=1 (fits 50%/200) ... drunk: N healing ...". A warning "auto potions: the game
   did not drink the ... potion": send the log.
48. The mouse cursor over the panel (no line at start). Open the panel (F7 in a game, and again from the Esc menu) and
   move the mouse over it, slowly and fast, across its checkboxes, sliders, a combo's open list, the title bar and an
   edge, and over a confirmation (Reset skills and attributes?): the cursor is the game's hand the whole time, with no
   arrow flashing in and out; clicks, drags, the wheel and typing a preset name work as before. In a game with the
   panel up (F7), pick an item up onto the cursor in the inventory and move it over the panel: an arrow of the panel's
   is drawn over the panel (the item's picture is beneath it), "overlay: the game shows no cursor of the system's over
   the panel (it draws its own into the frame, beneath the panel: an item held, a controller's cursor) - the panel
   draws one there" once a run; off the panel the item's picture alone, never two cursors. Put the item down: the hand
   again over the panel.
49. Map icon sizes, a picked-up item's icon at once, marks of monsters that are gone (log at start: "sites: server: a
   unit by type and id 0x48FE80 hits=1", "sites: server: a monster's record as its room is let go 0x505090 hits=1",
   "sites: map marks checked a game's monsters at +0x2630, its items at +0x2E30 (128 buckets, a unit's next +0x158);
   the rooms let go: the game's +0x1B0 (a list per act, their count +0x8), a room's next +0x20, its monsters +0x10 (a
   record's id +0xC, its next +0xD0, saved dead: 0x4 at +0x18)", and "settings: ... icons=100/100/100% ..."; no warning
   "sites: the map's marks: ..."). Sizes: Enemies on the map on (All enemies), the three item switches on; F7, Display:
   under "Which enemies" the sliders "Named enemy icon size" and "Enemy icon size", after "Runes on the map" "Item icon
   size", each 100 %. Drag each with the mini map up (Tab) and with the full automap: the ringed dots, the plain dots,
   and the star / gem / rune stone grow and shrink as the slider moves, still centred where they were; at 300 % a named
   enemy's name sits above its larger dot, not on it; at 25 % the icons are small dots. Let a slider go: one line
   "Named enemy icon size on the map 150 % (panel)" (Enemy / Item likewise). In legacy graphics (G) the crosses follow
   the same sizes. Save and Exit, load: the sizes are as they were (cabbycodes.toml's map_named_icon_size,
   map_enemy_icon_size, map_item_icon_size). The console: `cabbycodes iconsize named 200` ("the named enemies' icon on
   the map: 200 % of its own size"), `iconsize enemy 50`, `iconsize item 150`, and the status line "map: icon sizes
   named 200 %, enemies 50 %, items 150 %; checked once a second against what the game has (its units and the rooms it
   let go): ...". Pick-ups: drop runes and uniques (kill, or throw a few from the stash) and pick them up again and
   again, by a click, with the inventory open (onto the cursor) and closed, with Telekinesis, and in the middle of a
   fight while other monsters die and drop: each icon goes the moment the item leaves the ground, every time ("items: an
   item (level N) picked up - its icon goes", the first four), and an item dropped back on the ground gets its icon
   again. A line "items: N marked items no longer on the ground, as the game's own units say (no pick-up's notice came)"
   should not come in a plain game (it would mean a pick-up the notice missed: say how it was picked up). Marks of
   monsters that are gone: with Enemies on the map on (All enemies), let your mercenary or minions kill a champion pack
   or a unique out of the automap's sight (or kill one with poison and run): its dot and name go within a second ("enemies:
   N named and M other enemies' marks let go - D died out of the automap's sight, G are gone from the game (it has X live
   and keeps Y with the rooms it let go) - the first "NAME" (level L)"), where they stayed for the whole game before; a
   super unique killed so does not get its spawn spot back when you enter its area again. Walk away until an
   area's far rooms are let go (5 s) and come back: the marks of monsters still alive there stay (no such line for
   them). With the Boss Level Reset mod (the reporter's), reset a boss level from town and go back: the old marks and
   names are gone within a second of the reset (or of entering), and the new monsters are marked as you see them or as
   the area is read. The console's status counts "N enemies' marks let go as their monster died out of sight or was gone".
50. A lethal hit settled at its end, and switches that keep working when another plugin holds part of them (log at
   start, alone: "hooks: SUNITDMG_ExecuteEvents hooked at 0x44CE80", "hooks: SUNITDMG_FinalizeDamage hooked at
   0x44A9B0", "hooks: auto potions drink through the game's use request (the tick, and against a lethal hit the damage
   hook: before a melee hit lands, at any other's end)", "hooks: curse skill step hooked at 0x55A7E0", "hooks: Cursed
   monster modifier step hooked at 0x4A06B0"). Rejuvenations in the belt, "Rejuvenation before a lethal hit" on, Exit
   before death off: a missile or spell that would kill you (Hell, a caster pack or a boss's spell, at low life) leaves
   you alive ("auto potions: a kill taken away at the hit's end: the rejuvenation as if drunk before the hit of D, life
   L (it brought B)"), and no "a kill reached FinalizeDamage despite the guards - undone" follows; a melee one as in
   item 47 ("... a hit of D would kill you at L life"). Rejuvenation off, Exit before death on: a missile or spell that
   would kill you leaves the game at 1 life ("exit before death: a lethal hit was stopped at 1 life at its end - leaving
   the game"), a melee one as before ("... stopped at 1 life - leaving the game"); the character is alive at its next
   load. Both on: the rejuvenation is drunk first and you stay; with none in reach the game is left. God mode, the
   mercenary and minions protection, cannot be frozen / poisoned: as before. With the plugin that held FinalizeDamage in
   the report (send its d2rloader.log plugin list if you find which one; any plugin that hooks 0x44A9B0 after
   CabbyCodes has read the image does it, Celestial's monster-affixes among them): "hooks: SUNITDMG_FinalizeDamage not
   hooked - its entry changed after the image was read (now a jump to <its dll>+0x...): another plugin's hook or patch,
   and the loader takes one hook a routine", then "hooks: without FinalizeDamage a lethal hit is still settled at the
   end of ExecuteEvents (a rejuvenation, exit before death); god mode and protected pets go without their last guard";
   Rejuvenation before a lethal hit and Exit before death are not greyed, and behave as above. A plugin holding
   ExecuteEvents (Celestial's monster-affixes, when it loads first): the rejuvenation switch is not greyed, with
   "only below its line: a lethal hit is not met (the damage routine is not hooked)" under it and its slider's 0
   reading "off"; "Also below 30 %" still drinks one below 30 %; Exit before death is greyed ("damage routine not
   hooked"). A plugin holding the curse skill's step: "hooks: curse skill step not hooked - its entry changed after the
   image was read (now ...)", "hooks: cannot be cursed ends a monster's curse at the next server frame, from the tick
   (the curse skill's step is not hooked); the Cursed monster modifier's is still kept off"; Cannot be cursed is not
   greyed, "a curse lands for a server frame, then ends (the curse routine is not hooked)" under it; a curse cast on you
   (Amplify Damage, Decrepify) shows for an instant at most and goes ("cannot be cursed: the curse on you ended (state
   N: ...)").
51. Other plugins' hooks on the cube's routines, the item notice and the Automap key's UI var getter (log at start:
   item 30's and item 34's lines as they are now: "sites: cube: the transmute's call of the product routine 0x4F27BD"
   hits=1, "hooks: the cube's free of an ingredient hooked at 0x527D0A (the call; the routine at 0x43EC10 is not
   hooked)", the same for Clear Sockets' 0x5270FA and the transmute's 0x4F27BD, and no "hooks: item free hooked", "cube
   products hooked" or "item notice hooked at 0x535F60" any more; "game: key actions: Automap bound, ..."). Alone, as
   before: item 30 (three El Runes, an item with runes in its sockets and Hel with a Scroll of Town Portal, a full
   inventory: at your feet), item 34 (a pick-up identified) and a unique, set or rune item's icon gone as it is picked
   up (item 49). The debug console's transmute is no longer covered (nothing to test offline). With RuffnecKk's Remote
   Stash (the customer's setup: D2RMM, its plugin beside CabbyCodes): "sites: item free (on no inventory, not on the
   ground) its entry is another plugin's hook (a jump to d2rl-ruffneckk-remote-stash.dll+0x...): read and called
   through it, never hooked here" when it loaded first; Infinite cube ingredients is not greyed (no "item free not
   hooked"), the El Runes come back, and Remote Stash's own stash works as without CabbyCodes; "sites: the Automap key's
   UI var getter is hooked (a jump to d2rl-ruffneckk-remote-stash.dll+0x...): its UI vars read past the jump, as the
   panel gate reads them", no "sites: the Automap key does not ask a UI var where expected", "game: key actions:
   Automap bound": the automap open at Save and Exit is open again at the next load (item 11). With yinyin's Cube
   Output Quantity: the same "its entry is another plugin's hook" line for "cube: a recipe's products (ingredients used
   up)" when it loaded first, and a transmute makes what that plugin makes with the ingredients back. With Reimagined's
   Gem Bag: Identify on pickup on, the bag withdraws and deposits (item 46). A line "hooks: ... not hooked - the call at
   0x... is no longer the game's (now ...)" names a plugin that changed one of those calls: send the log.
52. Under D2RLoader 1.4.0 (a user's log, 2026-12-05, reproduced the same day in a test folder: "room: unlink unit",
   both point spenders and the wake NOT FOUND, "game: ground item removal MISSING", Loot filter drops and Extra drops
   greyed "the game's item removal not found"). With your 1.3.1, log at start: "sites: room: unlink unit (the item
   expiry's call) 0x44180B hits=1 ... moved +0", "sites: the item expiry's room unlink is 0x38EFE0 (the game's own)",
   the six "server: spend an attribute point" 0x52DD10, "server: spend a skill point" 0x438670, "skill: of the
   player's class" 0x436BD0, "skill: level and prerequisites" 0x339330, "skill: requirements" 0x339C00, "skill: the
   player's skills refreshed" 0x438970, each "hits=1 ... moved +0", "sites: points spent as the handlers spend them:
   the items worked out again 0x470C90, the player's skill 0x33DCD0, a skill's level 0x33D1E0", "sites: 144 of 145
   routines resolved exactly once", no NOT FOUND, "game: ground item removal bound" and "game: respec bound, point
   spenders bound": item 5's loot filter drops and extra drops and a death's wake in the home town (item 28) as
   before. Presets (item 8), now spent a point at a time as the game's handlers spend them: Reset, then Load a preset
   with skills in a prerequisite chain (a Sorceress's Frozen Orb, a Paladin's Blessed Hammer) - "character: preset 'x'
   loaded - 0 attribute and 0 skill points short", the skill tree and attributes as saved, the items whose strength or
   dexterity the preset meets usable at once (not red), the skill tree right without leaving the game. A preset that
   asks more than a skill takes (a hand-edited file: 25 in a skill) stops at its most, 20, and the log says how many
   points short. Under 1.4.0: "sites: the item expiry's room unlink is 0x3E2BF7A (the loader's own: a jump to
   D2RCore.dll+0xA1D810)", the same six sites and the points line, "sites: 143 of 145 routines resolved exactly once",
   "game: ground item removal bound", "game: respec bound, point spenders bound": Loot filter drops and Extra drops not
   greyed, the hidden items gone from the ground and the extra drops there; Presets not greyed, a load as above. Only
   "wake in town (after a death)" is "NOT FOUND (research had 0x4B6160: now CC CC ..., int3: the loader runs its own
   version of the routine)": a death's wake is the loader's own (you wake in the town of the act you died in; left to
   the loader, approved 2026-12-05).
