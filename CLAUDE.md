# D2RCabbyCodes - working notes

CabbyCodes for Diablo II: Resurrected (offline), built as a **D2RLoader plugin** (`d2rl-cabbycodes.dll`) and
shipped as a **D2RMM mod folder** that carries the plugin in `d2rloader/`, with no D2RMM settings and no game data
of its own (`mod/mod.js` writes nothing). Sibling projects: RE0/RE1/RE2/RE3/Fear3 CabbyCodes (same author, same house
style; those proxy a game DLL, this one cannot - `D2R.exe` imports only Blizzard's protector, so the community
loader is the injection point every runtime mod uses).

## Where the notes are

This file holds what every change needs: the rules, the layout and the build, the loader's facts, the tools. The
rest is in `notes/`, read when the work comes to it; the files are long, so grep them (a routine's name or RVA, a
switch, a log line) and read the part:

- `notes/approvals.md`: every hook and call of the game's that Joshua has approved, in the order they came: what was
  asked, what he chose, and what each may hook, call and write (nothing beyond it is approved).
- `notes/re-record.md`: the reverse-engineering record, a row a routine (its RVA, arguments, what it does, what the
  plugin does with it), and after it the layouts (the client's map, a unit, MonStats, D2Damage, the AI record, the
  Items rows, stat ids). "The record" in the notes and in the source's comments is this file.
- `notes/loot.md`: Loot (the drop sessions), Extra drops for elites only, Why a unique dropped nothing, The loot
  filter asked first, Drops picked among what the filter shows, A latent sunder charm, The search, Chronicle drops,
  Perfect rolls' class item skills, A superior item's kind, Max affixes, Best affixes (the automatic affix too).
- `notes/item-seeds.md`: Item seeds, Seeds in the saves, The item seed model.
- `notes/character-and-combat.md`: the Mana-cost hook, God mode, Experience at a kill's full worth, Damage cheats,
  A lethal hit settled at its end, Poison cure, Cannot be cursed, Passive mercenary and minions, Permanent revives,
  Enemies without immunities or affixes, Character (respec and presets), Stamina, Movement speed.
- `notes/items.md`: Consumables, Auto potions, Keys, Item level, Durability, Infinite gold, NPC item services
  without their quests, Infinite cube ingredients, Identify on pickup, Ignore item requirements.
- `notes/world.md`: The home town, All areas terrorized, Heralds (D2RCore's).
- `notes/map.md`: Chests, unique, set and rune items on the map, All enemies on the map, What a read of an area
  sees, Named enemies read ahead, Map reveal, The icons' sizes, A picked-up item's icon at once, Marks of monsters the
  game has no more.
- `notes/ui.md`: Kept between games (the automap and Show Items), Cinematics close the automap, Health bars.
- `notes/overlay.md`: the panel's renderer (its D3D12 device, where the game's frames go, RTSS, ReShade and other
  dxgi.dll wrappers), and the mouse cursor over the panel (the game's).
- `notes/performance.md`: What runs when (the work of each frame, each server frame and the plugin's own threads, and
  what it costs; the log's writer thread, its switch and level; `cabbycodes perf`).
- `notes/d2rmm.md`: the D2RMM mod: what it carries, the options it once had, how D2RMM runs a mod.js.
- `notes/dead-ends.md`: what was tried and given up, and why; read it before a design is made again.
- `notes/test-checklist.md`: Joshua's checklist, an item a feature, with the log lines to look for.

A note named elsewhere ("see Item seeds", "the record: superior step", "item 44", "Dead ends") is in the file named
for it above. Until 2026-11-07 all of it was in this file, so the README and a few comments still say CLAUDE.md for
the record. New notes go with their kind: a routine in the record, an approval at the end of the approvals, a
feature's design in its topic's file (a new topic, a new file, listed here), its checklist item at the end of the
checklist. This file is read at every start: it keeps only what every change needs.

## Rules

- **Never patch the game on disk.** Everything is runtime, through the loader. The D2RMM mod has no settings page
  and writes no game data: its one option, the rune numbers (asked for 2026-09-27, a D2RMM data change in
  `mod/mod.js`), was taken out 2026-10-01 (Joshua: "we shouldn't have this setting anymore and no settings page").
  Options go in the in-game panel, or nowhere.
- **No absolute addresses in code.** Every routine is found by byte signature (`src/sites.cpp`) and checked
  with the loader's expected-bytes contract before a hook. RVAs live only in the notes (this file and `notes/`), as
  seeds and record.
- **All game-code hooks go through D2RLoader** (`InstallInlineHook`) so they are tracked and restored (not
  chained: a routine takes one plugin's hook, a second is refused). MinHook is used only for the DXGI Present/ResizeBuffers/CreateSwapChain entry hooks of the overlay
  (the way the other overlay plugins do it); the game's own present routine, which the overlay falls back to, is
  hooked through the loader like every game routine.
- **Game memory is written only from the game's server thread**, inside our hooks (the regen tick, the damage
  hooks). The present thread draws and flips atomics; the watchdog thread saves settings and drives the exit.
  The UI thread (the loader's per-frame UI callback) only reads the client's side: the health bars, and a
  preset save (the client's copy of the character's attributes and skills). Two exceptions (approved): the map
  reveal builds the client's rooms and puts them on the automap, only through the game's own routines, on the
  thread the game itself does both on; and keeping the automap and Show Items between games presses the Automap
  and Show Items keys at a game's load, through the game's key-action table (D2RCore's wrappers where it has
  them), on the thread the game runs its key bindings on (and, from 2026-10-03, the same presses once a cinematic of
  the game's that closed the automap is over: asked as "when changing acts it seems the map gets closed even if it's
  set to stay open"; no new call, the panel gate's rules read). The item level (approved 2026-09-27) adds to the name the
  game's item-name builder returns, in that hook on the thread that asks (UI), and brings the first of the plugin's
  two code patches: a branch of the server's item writer turned into a jump through the loader (`PatchJmpRel32`), for
  the session. The second (best affixes, approved 2026-09-27) points the rare affix step's two calls of D2RCore's
  affix picker at the game's picker wrapper (`PatchCallRel32`, the same arguments), for the session. The NPC item
  services (approved 2026-09-29) put a service in its NPC's menu with the game's own routine for that entry, called
  on the UI thread inside the hook on the menu's opener, where the game calls it itself; and on the server thread
  the tick writes one byte of the game's own NPC table (the quest of the NPC's record), put back when the switch
  goes off or the plugin unloads, as god mode sets the game's no-damage switch. Infinite cube ingredients (approved
  2026-09-29) moves the items a transmute gave up into the inventory or onto the ground only through the game's own
  routines, inside the hook on the transmute's call of the cube's product routine, on the server thread that runs it.
  Auto potions (approved 2026-11-07) drink through the server's handler of the client's use request, handed the request
  the client's belt routine would send, on the server thread (the tick, and the damage hook for a lethal hit: before a
  melee hit lands, at any other's end once the game's own code is through, where life is set as exit before death sets
  it; approved 2026-11-12), and play the drink sound with the game's sound routine from the UI pump.
- **New game calls or hooks need Joshua's approval** before they go in. What he has approved so far, in the order it
  came (what was asked, what he chose, and what each may hook, call and write: nothing beyond it is approved), is in
  `notes/approvals.md`: read it before a hook or a call of the game's goes in or changes, and add each new approval
  at its end.
- **Nothing looks at every frame for what an event announces, and no thread of the game writes a log line**
  (Joshua, 2026-09-28: "things that run every frame ... a game hook we could watch instead or event based
  functionality"). A piece of the UI callback waits for what the loader or the game says happened (a lifecycle
  event, a UI message, a switch of ours) behind one read of a flag, with a look once a second for what nothing
  announces (`src/gate.h`); only the health bars work at every frame, and only while they have monsters to follow.
  A log line takes the loader 5 to 9 ms: the game's threads hand theirs to the writer thread (`src/log.cpp`). See
  What runs when (`notes/performance.md`).
- **Every item a loot switch makes must be one a vanilla game can make** (asked 2026-09-27): its affixes, values
  and flags within the game's own rules for that base, level and quality, and nothing the seed saved with it
  contradicts (see Item seeds, `notes/item-seeds.md`).
- **Only the saved seed is chosen, and nothing is looked up while playing** (Joshua, 2026-09-28). A save keeps one
  seed with an item, the unit's; the item's own seed is in no save, so nothing is tied to it later. The loot
  switches act in the generator; what the saved seed rolls (an armor's base defense) is never written to an item:
  the item is made from a unit seed that rolls it. No search threads, no waits, no seed files: a seed is a handful
  of multiplications inside the item's creation. Every item still gets everything its switches ask for.
- **Joshua commits and pushes.** Do not `git commit`/`push` unless asked.
- **No self-driven game testing.** Build, `make install`, and hand over a short checklist with the log lines
  to look for (the items so far: `notes/test-checklist.md`). Joshua plays and reports; `d2rloader/logs/cabbycodes.log`
  is the evidence.
- Offline only. D2RLoader cannot run Battle.net play; `game::is_online()` exists for a gate if that changes.

## Layout

```
src/plugin.cpp        entry points, settings load/save, lifecycle + UI-message listeners (which also say when
                      the pieces of the UI callback have something to look at), console command, the worker
                      (resolve sites -> bind -> hook), the watchdog (saves, Save and Exit ladder; woken, not polling)
src/log.*             the log: the game's threads hand their lines to a writer thread, the plugin's own threads,
                      warnings and trace = true write at once; the switch that leaves it out and the least severe
                      kind of line it takes (tests/test_log.cpp)
src/gate.h            when a piece of the UI callback works: after something happened, and at a safety pace
                      (tests/test_gate.cpp)
src/perf.*            what the plugin's own work costs, timed in the game (the console's perf; tests/test_perf.cpp)
src/watchdog.h        waking the watchdog
src/sites.*           signature table + resolver over the decrypted image; derived data addresses
src/game.*            typed wrappers over the stat helpers, unit readers (guarded), local-player identity, the
                      antidote's state cure; the server game's own unit lists and the monsters it keeps of the rooms it
                      let go (read, for the map's marks)
src/hooks_game.*      the loader-tracked hooks: tick, damage (multiplier, pets, freeze/poison; a lethal hit of yours
                      settled at its end: a rejuvenation, exit before death), kill decision (the last guard), death
                      penalties, mana cost, exp (the player's award and the mercenary's; a kill's worth for one
                      receiver and the ExpRatio getter it asks: a kill at its full worth), item use (should-remove
                      predicate, tome quantity), key use, item
                      wear (a hit's, Impale's), item name (item level), the drop core, the quality step, the
                      property roll, the class item skill step, the superior step's test of a kind, the magic,
                      rare and crafted affix steps, the affix picker and
                      the automatic affix picker (loot), item creation (the unit seed), the two curse steps, the vendor payment, a town
                      portal's cast, town end and use, a death's wake, the client's portal trip, the client's NPC
                      menu, the transmute's call of the cube's product routine and that routine's calls of the item
                      free and the socket contents' free (calls, not routines: callsite.h), the protected-stat test
                      (god mode), the pick-up's call of the item notice (identify on pickup; a pick-up for the map's
                      items), the
                      AI dispatcher, the enemy test
                      and the kept target's getter (passive pets), the killself timer (permanent revives), the
                      automap's marker decision (enemies, chests and items on the map), the requirement test (ignore item
                      requirements), a hit's resistance and the client's mod loop (no enemy immunities), a monster's
                      mod add, the rollers' mod test and the run of a monster's mods' makers (no enemy affixes), the
                      game's present routine (the panel's way past an overlay that took DXGI's Present); the item
                      writer patch, the rare step's picker calls
src/cheats.*          switches (atomics), Status snapshot, why-not reasons for the panel
src/movespeed.h       movement speed: the bonus in the player's base velocitypercent, put on top of the game's own
                      again wherever the base is not what the tick wrote (each game's character starts at 100, with
                      the same id; the rule, tests/test_movespeed.cpp)
src/terror.*          all areas terrorized: every act's manual zone (and the Moo Moo Farm's) applied as a Worldstone
                      Shard applies it, from the tick; switched off, the manual terror taken off
src/arealevel.*       Levels table (loader data-table service) + localized names (loader localization service) for area levels
src/loot.*            the loot switches: drop sessions (loot filter only, Chronicle only - either will do with both -,
                      every pick, extra drops: for every kill
                      and chest, or for champions, uniques, bosses and Heralds only; a drop made only in a form
                      the filter shows, from the item creation hook, and the ones it hides made up for by picks
                      among what it shows; the console's dropcheck), superior/ethereal/
                      socketed at the item generator's quality step, perfect rolls (property roll, class item
                      skills, a superior item's kind), max affixes (the magic, rare and crafted affix steps topped
                      up), best affixes (each pick of those steps kept at the best version of its affix), counters
src/superior.h        a superior item's kind under perfect rolls: which of the kinds that go on an item is the best
                      (the rule; loot.cpp asks it from the hook on the game's test of a kind;
                      tests/test_superior.cpp)
src/dropodds.*        what a treasure class can drop that the loot filter shows: the drop core's walk as how often
                      it comes to each item, the quality roll as chances, the forms the generator makes of a quality
                      (a unique that came, ethereal, sockets), the picks among what is shown; tables through the
                      loader, the game asked only through what loot.cpp hands it; a unique or set item of a row
                      that is wanted whatever the filter says (the Chronicle's) kept too (tests/test_dropodds.cpp)
src/chronicle.*       the Chronicle (3.3's record of the uniques, set items and runewords found): the game's own lists
                      of its unique and set item entries and the local player's maps of those found, read where the
                      game keeps them (server thread); which rows it misses, less the ones kept as drops in this
                      game (the map and list readers in the header, tests/test_chronicle.cpp)
src/itemseed.*        the seed a save keeps with an item (the unit's): under perfect rolls a new armor is made from
                      one that rolls its top base defense (the item creation hook), and checked; the arithmetic is in
                      the header (tests/test_itemseed.cpp)
src/healthbars.*      monster health bars and the boss bar: MonStats copy (game thread), monster walk + projection
                      (UI thread, from the UI pump), ImGui drawing (present thread)
src/consumables.*     infinite town portal / identify / potions: Items rows classified once per game (game thread),
                      asked by the item-use hooks on the UI and game threads; infinite keys (asked by the key-use hook)
src/potions.*         auto potions: healing and mana potions drunk as their triggers ask (when one fits the room left,
                      below a percent or a number, what a running potion still has to give counted), a rejuvenation
                      against a lethal hit as if drunk just before it (the damage hook) and below a line, the mercenary's
                      healing; the Items, CharStats and ItemStatCost rows and the calc code read per bank (game
                      thread); the drink is the client's use request handed to the server's handler of it (the tick,
                      server thread), its sound played from the UI pump; the rules, the belt's slide-down and the
                      request's bytes are in the header (tests/test_potions.cpp)
src/curses.*         cannot be cursed: the States rows classified per bank (game thread: a curse that can be cured),
                      asked by the two curse hooks; the curses already on the player ended from the tick (all of
                      them, a server frame late, while another plugin holds the curse skill's step; the rule is in
                      the header, tests/test_curses.cpp)
src/hometown.*        the home town: each act's town and its waypoint (ActInfo and Levels rows, game thread), the
                      town end made in the home town, a portal into another act used, a death's wake taken on to
                      the home town, the client kept from going through such a portal ahead of the server (the
                      choice and what a use comes to are in the header, tests/test_hometown.cpp)
src/npcservice.*      imbues, sockets and personalizing without their quests: the NPC of each service found in the
                      game's NPC table and in the client's quest rows (at bind), the quest taken out of its record
                      while the switch is on (the tick), the service put in its menu by the game's own routine (the
                      hook on the client's menu opener, UI thread); the rule is in the header
                      (tests/test_npcservice.cpp)
src/callsite.h        a hook on one of the game's call instructions, not on the routine it calls (the loader's hook
                      over the call's five bytes): the thunk that enters the impl as the routine would be; where other
                      plugins hook the routine's entry (the cube's three calls, the pick-up's notice)
src/cube.*            infinite cube ingredients: a transmute marked (the hook on the transmute's call of the product
                      routine), the ingredients it uses up and Clear Sockets' socket contents kept from its frees of
                      them (the hooks on those calls), then handed back to the
                      inventory, or at the feet, the way the quest reward giver hands an item over (game.cpp); what is
                      kept and the order it goes back in are in the header (tests/test_cube.cpp)
src/autoid.*          identify on pickup: the item the pick-up routine has just moved identified by the game's own
                      routine, before or after the pick-up's notice to the clients (the hook on the pick-up's call of
                      the item notice, server thread); when, by where the item went, is in the header
                      (tests/test_autoid.cpp)
src/passive.*         passive mercenary and minions: the thread marked for the length of a passive pet's AI tick (the
                      hook on the AI dispatcher, server thread), and while it is, no unit is an enemy (the enemy test's
                      hook) and no target is kept on the monster (the kept target getter's); which pets, and the
                      mark, are in the header (tests/test_passive.cpp)
src/revive.*          permanent revives: the killself monster mod's timer not run for a revive of the local player's
                      (the hook on the timer, server thread), which pets by the game's own pet lookup; Revive's pet
                      type read from its Skills row (game thread, the tick); the rule is in the header
                      (tests/test_revive.cpp)
src/enemies.*         enemies without immunities or affixes: an immunity of a monster not yours counted as none (the
                      hook on the routine a hit's resistance step hands the defender's resistance to) and taken off the
                      client's copy for the hover (the hook on the client's mod loop, UI thread), the affixes the game
                      rolls for uniques left out of a monster's mods (refused to the rollers, taken out of what a maker
                      wrote in before the makers run, mod 13 kept in a list left empty, not added; which mods from the
                      MonUMod rows, read on the server thread); the rules are in the header (tests/test_enemies.cpp)
src/requirements.*    ignore item requirements: the requirement test's hook (any thread) takes level, strength and
                      dexterity as met for the local player, or its mercenary, and asks the routine's later tests
                      again (the game's data tables read, the restricted-socket test called); a switch changed in a
                      game, the tick has the game work that unit's items out again; the rule is in the header
                      (tests/test_requirements.cpp)
src/itemlevel.*       item level after an item's name: Items and ItemTypes rows classified per bank (game thread),
                      the level added by the item-name hook (UI thread)
src/mapreveal.*       the area pass: the current area's rooms built and, as the switches ask, revealed on the automap
                      and handed to mapmarks (UI thread, no hook; started by the loader's area and game events)
src/mapmarks.*        named enemies, landmarks and area names at exits on the map: the Objects, MonStats, SuperUniques
                      and Levels rows and the levels' names (game thread, the tick), a room's layout read in the area
                      pass (its own preset units: the objects' icons and the waypoint's floor tiles put on the automap
                      by the game's own routines, the super uniques' and bosses' spawn spots noted, the warps' tiles;
                      its warp links and its edges with other areas' rooms, walked over its collision map, for the
                      exits), and the hook on the automap's marker decision (a named enemy's red cross and name, its
                      mark kept where it was last drawn, the spawn spots, the exits' names of the player's area); the
                      named enemies the server has made in an area entered (roomfill.cpp hands them over, server
                      thread), named as the client names them, marked at the automap's next draw; once a second (the
                      tick) the marks whose monster the game has no more, live or kept with a room it let go, let go;
                      the markers at the panel's sizes; the rules (the game's name formatter, a random unique's name
                      stream, a champion's type, when a mark is gone) are in the header (tests/test_mapmarks.cpp)
src/roomfill.*        the shrines the game rolls, for the landmarks, and the named enemies: an area entered (server
                      thread, the tick), its rooms built for the game's own fill pass to fill, a few a frame; then the
                      objects in them read and handed to mapmarks, which puts those with an icon on the automap (UI
                      thread), and the monsters, whose named ones it marks; an area's full read as it is first entered
                      and again only when a switch asks for more (the landmarks: only areas whose object groups can roll
                      an object with an icon; the enemies and the chests: every area but a town; none of them in a level
                      whose record keeps no units as its rooms are let go), every other read from the rooms the server
                      has built and filled now (it lets the others go), a mark outside them kept; the chests'
                      objects (id, class, mode, place) handed to maploot, and the items on the ground of the area the
                      character is in read when something dropped, an area was entered or a switch changed
src/maploot.*         chests, unique, set and rune items on the map, icons only: the Objects rows (what opens for loot:
                      super chests, quest chests, chests, the rest) and the runes among the Items rows (game thread, the
                      tick), the server's reads handed over by roomfill, the client's objects and items the automap's
                      pass hands the hook (opened, on the ground), the pick-up's notice (the item held off the map
                      until the client has it off its ground; once a second, a marked item the game has off the ground
                      goes as for a pick-up); drawn at the panel's size at the local player's own
                      call with the game's sprite draw (the automap's chest tiles where it draws an object's icon, the
                      plugin's item icons centred where it draws a cross); the plugin's icons registered with the loader
                      and loaded by the game's sprite loader; what the game throws away as it lets a room go (the
                      classes' Restore, the LevelDefs rows) drawn only while the client has it; the rules (the chest
                      rule, the picker, what the game keeps of a room it lets go, where a cell and a cross go) in the
                      header (tests/test_maploot.cpp)
src/mapicons.h        the plugin's icons for the map (a gold star, a green gem, an orange rune stone; the enemies' red
                      dot, ringed in orange for a named one) painted as RGBA,
                      and the game's HD sprite file format they are registered in (tests/test_maploot.cpp)
src/remember.*        the automap and the two Show Items keys kept between games: read while playing (when a key,
                      a button or a panel says so), put back at a load by pressing the keys through the key-action
                      table (UI thread, no hook); what a cinematic of the game's does to the automap not recorded,
                      and undone once it is over
src/character.*       respec and skill/attribute presets: requests from the panel, carried out by the tick (points
                      spent a point at a time as the server's handlers spend them, a skill's most points from its
                      Skills row through the loader; tests/test_presets.cpp), the presets file
                      (cabbycodes.presets.txt beside the settings) written by the watchdog
src/presets.*         the presets file format (text in, text out; tests/test_presets.cpp)
src/config.*          TOML read/rewrite of [cabbycodes]
src/overlay.*         ImGui panel, window subclass, visibility rule (pause menu / F7)
src/overlay_d3d12.cpp DX12 host: probe swap chain, MinHook Present, render; the panel follows the game's frames into
                      the swap chain that shows them, is drawn from the game's present routine while another hook
                      leaves the Present hooks out (RTSS), unwraps a dxgi.dll wrapper's proxies (ReShade) to hook
                      beneath it, and the watchdog's look says why when the panel is up and nothing is drawn
src/mem.*             guarded reads (VEH), PE sections, pattern search, image snapshot
src/dev.*             DEV builds: command file poller (d2rloader/logs/cabbycodes.cmd)
tools/                RE helpers over the runtime dump, a CASC reader for the game's data files, the seeds in the
                      stash files against their items (see below)
tools/seedmodel/      research, not in the plugin: a model of the item generator (what an item's own seed makes,
                      checked against the game), its checks and a search over all seeds (host builds)
mod/                  the D2RMM package: mod.json (no settings), mod.js (writes no game data; logs one line)
res/                  manifest (ABI 4), default TOML (embedded + shipped), version resource
```

Build: `make` (DEV=1, `build/dev/`), `make DEV=0` or `make dist` (release, `build/release/`), `make install`
(global plugin dir), `make install-mod`, `make install-d2rmm` (copies the dist folder into D2RMM's mods),
`make package`, `make test` (wine; test_itemseed runs over the armor
rows of the loader's compiled tables under `GAME_DIR`, or `D2RCC_EXCEL`; test_dropodds has the game's quality roll,
drop core walk and generator steps written a second time, and a small game of its own, with a Chronicle;
test_chronicle builds a map of the game's layout and reads it back), `make seedfinder` and
`make seedmodel-test`
(host builds of tools/seedmodel). `config.mk` holds `GAME_DIR`, `MOD_NAME`, `D2RMM_MODS_DIR`.
Launch: `scripts/d2r-loader.sh` (umu-run, Battle.net prefix, Proton verb `run`), or D2RMM's Run Game.

## Loader facts learned

- Build 3.3.0 / 93847, exe base 0x140000000, image decrypted before plugins load (a probe signature is
  polled; `EVENT_SetEvent` is the probe because D2RCore does not patch it).
- D2RCore patches the entries of `GetUnitStat`, `SetUnitStat`, `AddUnitStat`, `GetUnitBaseStat` (10/6/10-byte
  `FF 25` jumps) and of `SKILLMANA_Consume`, `SetStatListStat`, `PostStatList`. They can be called (our
  signatures start past the patch; twins are told apart by the patched entry) but not hooked.
- `PatchCallRel32`/`PatchJmpRel32` targets must be inside `D2R.exe` (SDK contract). A call site cannot be
  redirected into the plugin; only `InstallInlineHook` gets plugin code in.
- The loader's Native Hooks (`InstallInlineHook`) are MinHook's: D2RCore.dll carries it (its `MH_ERROR_*` strings,
  HDE64's opcode table at RVA 0x6FBEB0; the installer is D2RCore 0x47D960). So a routine whose entry has a short
  Jcc or a RIP-relative operand can be hooked: the trampoline turns the Jcc into an absolute one and moves the
  displacement. Checked for the protected-stat test with the plugin's own MinHook over the dump mapped at the
  game's base (scratchpad harness/hookcheck.cpp, 2026-09-30): the trampoline answered as the routine for all 672
  combinations of stat, unit type and switches. Its limits are MinHook's: no LOOP/JRCXZ out of the first five
  bytes, no jump back into them.
- `ThreadService::runOnUiThread` returns `OwnerInactive` (4) while `LoadPlugin` runs. Queue from a thread
  after load; the watchdog retries once a second until accepted. UI callbacks then run every root-widget update:
  the pump re-queues itself, so it is a once-a-frame callback on the game's UI thread, the thread and phase where
  the game's own widgets read client units and project them (the health bars run there, no hook needed).
- The loader's tables are the game's own memory: D2RCore's `getTable` reads the bank's data tables (TreasureClasses:
  the rows at +0xD78, their count at +0xD80, 0x150 bytes a row; its code at file offset 0x409EE8 of D2RCore.dll), so
  a treasure class the drop core is handed lies among the TreasureClasses rows. `TableView.revision` is the table
  load's. The compiled `treasureclassex.bin` is another thing (0x304 bytes a row, names and chances as in the txt).
- `DataTableService::getTable` answers only on the game (server) thread (`Busy` elsewhere); the pointers expire at
  the next table load. Copy what is needed there (the tick does, once per game).
- Widget calls (`dispatchUiAction`) must run on the UI thread. Save and Exit = `PausePanelMessage` /
  `ExitGame` (learned from the UI message log), preceded by `PanelManager`/`OpenPanel`/`PauseLayoutGarden`.
- Pause menu: `PanelManager` `OpenPanel`/`ClosePanel`/`UnloadPanel` with text `PauseLayoutGarden`;
  `PausePanelMessage` `Close`; leaving: `FrontEndNavigation`/`ToFrontEnd`.
- UI messages that come every frame: `InputMessage`/`MouseMove` and `MonsterHealth`/`ClearInfo` or `SetInfo` (the
  hover bar), one after the other, so a log that only collapses repeats of one message writes them all (the run of
  2026-09-28: 1,805 of the DEV log's 2,000 lines). They are told apart first and never logged. The others of a game:
  `InputMessage` `KeyDown`/`KeyUp` and, for a key that is bound, `BindingDown`/`BindingUp` right after it,
  `LeftMouseButtonDown`/`Up`, `RightMouseButtonDown`, `CharacterTyped`; `PanelManager` `LoadPanel`/`OpenPanel`/
  `ClosePanel`/`UnloadPanel` with the panel's name, sent inside the call that opens or closes it (`AutoMap` and
  `ShowItemsPanel` among them: a key pressed through the key-action table logs its panel's message before the
  press returns); `ScrollController`/`ManualScrollInput`; `Waypoints` `SelectTab`/`SelectWaypoint`.
- The loader's lifecycle events come on the UI thread, `LevelChanged` before the loading screen of the area goes
  (a second before, at a waypoint between acts), so an area's work can start with its first frame.
- Under Proton the game presents from its UI thread (one thread id for the present hook, the window and the UI
  callback), so whatever the UI callback, the UI message listener or the present hook does is a frame's time.
- The panel's renderer (its D3D12 device; where the game's frames go and what took them past the panel's hooks:
  frame generation in the driver, RTSS; ReShade and other dxgi.dll wrappers): `notes/overlay.md`.
- Lifecycle `LocalPlayerReady.playerId` is the unit id (1 offline). The global server unit table does not
  list the player; the server unit is recognised by id in the hooks (every player passes the regen tick).
- Character badges ("soft modded", "plugins") come from the loader's `<char>.d2rl` sidecar, not the save.
- The sidecar `<char>.d2rl` (read in D2RCore 2026-09-28, RVAs of D2RCore.dll, whose own routines have names in the
  Ghidra project): "D2RL", u16 version 2, u16 header length 0x2C, u32 payload length, the payload's SHA-256 (+0x0C),
  then the payload: +0x08 the .d2s's checksum, +0x0C its size, +0x10 its SHA-256, times, a history (a count of
  sidecars, the SHA-256 of the one before), the game's version and build, the mod, the plugins with their versions.
  It is sealed: an ECDSA P-256 signature (64 bytes, the public key beside it) over SHA-256("D2RL-SEAL-V2\0" and the
  serialized record), verified at 0x4F3C80 (the digest: 0x8FD0). The character list's reader
  (ReadOfflineCharacterSummaryWithEnvironment 0x82DE70) gives a character a status: 0 no sidecar, 1 one that does
  not read or whose seal fails, 2 one that names another .d2s (0xB450 compares checksum, size and SHA-256), 3 one
  that names this .d2s. Only with 3 are the recorded mod and plugins compared with the running ones (0x3B7DA0: the
  badges, and issues from 0x20 up ask before the launch, LaunchFrontendCharacterWithEnvironmentWarning 0x834D80);
  with the others there are no badges and no question. A save writes a new one after the .d2s is closed
  (CloseD2sFileWithEnvironment 0x82D040), its history taken from the one that is there when that one's seal holds
  (0x4F3E40), whatever .d2s it names. A .d2s changed by hand is therefore status 2 until the next save.
- D2RLoader 1.4.0-beta (2026-12-02; reproduced 2026-12-05 after a user's log, in a test folder beside the game: the
  zip's files, links to the game's, `GAME_DIR=<folder> scripts/d2r-loader.sh`, the DEV build's dump): ABI 5, takes
  plugins of ABI 2 to 4. It runs its own versions of more of the game, and fills the game's with int3 (229 runs, 206
  KiB): the room unit lists (0x38EFE0 among them: D2RCore's exports AddUnitToRoom, RemoveUnitFromRoom, SortRoomUnits)
  and all 99 client command handlers of the packet table 0x1D2A790 (0x4B3C70.., 0x4B6160..0x4BDC10, ...), whose
  entries now name stubs of its section (`jmp [rip+slot]`, 0x3E2C304 on); the game's dispatcher is gone (nothing reads
  the table: D2RCore's DispatchServerPacket 0xA16AA0 runs its own table). Every live call of a routine it took is sent
  to such a stub (3,532 rel32 changed; the item expiry's unlink call 0x44180B now calls 0x3E2BF7A). What the plugin
  calls or hooks besides is still reached (its callers kept; the use-item and NPC service workers 0x4F40C0 / 0x4FC230,
  the pick-up 0x471950 and the transmute 0x4F2490 among the 3,299 game routines D2RCore's records name), and none of
  them calls into the int3. The plugin's v1.6.1 log under it: the room unlink, both point spenders and the wake NOT
  FOUND, "ground item removal MISSING" (Loot filter drops and Extra drops greyed). From 2026-12-05 the unlink is the
  routine the item expiry's call names, and presets spend points through the routines the handlers call for each
  point, under every loader (the loader's own handlers call the same ones; the record: spend points); the wake has no
  live game routine there and is left to the loader (a NOT FOUND line shows the bytes at the research RVA: "int3: the
  loader runs its own version"). The user's build string
  was '3.3.94995' (?); with this install 1.4.0 says '3.3.0' (93847), as 1.3.1 does.
- Under Proton the `waitforexitandrun` verb waits for the prefix's wineserver (Battle.net) forever; use `run`.
- A log line takes the loader about 5 ms (2,458 lines of a run: 7 gaps under 5 ms, most 5 to 9; again 2026-09-28:
  1,891 pairs of lines, none closer than 4 ms, half of them 8 or more): nothing that is timed may count it
  (`log_spent_us`), nothing that happens per item may log without a limit, and a thread of the game hands its
  lines to the writer thread (see What runs when, `notes/performance.md`).
- Other plugins' hooks (read in D2RCore 1.3.1, 2026-11-03). `InstallInlineHook` (0x47D960) is D2RCore's MinHook:
  `MH_CreateHook`, then the trampoline written to the plugin's `original` (0x47DBCB) before `MH_EnableHook`
  (0x47DBD2), so a hook can go in while the game runs (no call meets a null original). A second hook on an entry is
  refused (ALREADY_CREATED): no chaining. The hook writes a 5-byte `jmp rel32` to a relay beside the image (`jmp
  [rip+0]` and the detour's address) and leaves every later byte as it was. `CheckExpectedBytes` (0x47CE20 ->
  0x47F2A0) memcmps a guarded copy of the live bytes: any hook makes a check over an entry fail. What other plugins
  hook first is therefore found (sites.cpp `behind_a_hook`) but never hooked here; D2R Reimagined 3.1.0's bundle (36
  plugins, read 2026-11-03): Pyre's loot filter 0xD76E0, Controller QOL Updates 0xC66A0 / 0xC6E90, Gem Bag UI's check
  over 0x535F60. Where the plugin needs a routine the game calls from everywhere and other plugins take (the item free
  0x43EC10: RuffnecKk's Remote Stash; the cube's product routine 0x5269C0: yinyin's Cube Output Quantity; the item
  notice 0x535F60: Gem Bag UI's check), it hooks the game's own call of it where a switch acts (`src/callsite.h`, from
  2026-12-04): InstallInlineHook asks for no routine's entry, and over a `call rel32` MinHook's trampoline carries the
  call as an absolute one; the impl calls the routine at its entry, through whatever hook is there. Remote Stash also
  hooks the UI var getter 0xCE500 and the panels' open 0xCD7C0 and close 0xC7D30: the Automap key's vars are read past
  the jump (sites.cpp).

## Tools (scratchpad `re/` holds the dump, the fixed PE and a Ghidra project `D2Rq`)

- DEV builds dump the decrypted image to `d2rloader/logs/D2R-<build>.dumped.exe` (or `cabbycodes dump`).
  `tools/fix_dump.py` rewrites section headers so the dump loads in Ghidra (`*.fixed.exe`).
- `tools/disasm.py dump rva [len]`, `tools/make_sig.py dump rva [len]` (wildcard the rel32/RIP operands by
  hand where it does not), `tools/pdata.py dump rva...` (function bounds, chained unwind),
  `tools/xrefs.py dump rva...` (callers), `tools/find_stat_sites.py dump --stat N` (stat helper call sites).
- `analyzeHeadless <proj> D2Rq -process D2R-93847.fixed.exe -noanalysis -scriptPath tools/ghidra
  -postScript DecompileAddrs.java <rva...>` decompiles a reading list.
- Verify every new pattern is unique in the dump before adding it to `sites.cpp`.
- A harness (a mingw exe run under wine, kept in the scratchpad) maps the dump at the game's base and runs the
  plugin's sites.cpp over it, or the game's own routines: link it at another base (`-Wl,--image-base=0x300000000
  -Wl,--disable-dynamicbase`, else the dump cannot be mapped at 0x140000000) and map the dump executable. The data
  tables are not in the dump (the array 0x2A9A580 is empty there): they are made from the loader's compiled rows
  (the record: superior kind test), the units from the record's layouts, and what goes too deep is given a stub at
  its entry (`mov rax, imm64; jmp rax`).
- The loader ships the game's excel tables as text: `<game>/d2rloader/data/compiler/3.3.0/data/global/excel/*.txt`
  (monstats, monstats2, levels, skills, ...). A MonStats class id is the row among the compiled rows (skip the
  "Expansion" divider); MonStats2 rows join by MonStatsEx.
- `tools/stash_seeds.py [--also file]... file...` reads stash files (.d2i, PlugY-format .d2x) and characters (.d2s)
  with the game's tables (the loader's txt copies under `GAME_DIR`, or `--excel`) and says which items have a seed
  that does not roll their base defense or picture; `--fix --backup <dir>` gives those a seed that does, the game
  closed (a character's checksum is written with them, its sidecar never; `--copies <before> <after>` hands the
  seeds of an earlier fix to the copies of its items; see Seeds in the saves, `notes/item-seeds.md`). `--all` lists
  every item with a seed.
- `tools/casc_extract.py <CascLib> <game dir> <out dir> <data path>...` reads files from the game's CASC storage
  with the CascLib D2RMM ships (`<D2RMM>/tools/CascLib.so`): string tables (`local/lng/strings/*.json`),
  `hd/items/items.json`, sprites, excel txt (in 3.3 identical to the loader's copies). What D2RMM mods read.

Terror zones: the game's strings name the module (`D2Common\src\Levels\DesecratedZones.cpp`,
`data/hd/global/excel/desecratedzones.json`); `tools/data_xrefs.py` finds the code from the strings. The
loader's own sections (`.maho` jump table, `.seija`, `.koishi`) sit at 0x3E29000+; a call into `.maho` is
a D2RCore reimplementation of that routine: the slot's `jmp [rip+x]` pointer (in the dump) gives its D2RCore RVA
(base 0xC0DE5000000). `<game>/D2RCore.dll` is an ordinary PE without symbols (its export-like name table has no
game names); Ghidra's headless import with analysis takes about 5 minutes, and its .data table of the game routines
it calls ({pointer set at run time, game RVA, 0}, 0x18 apart) says which vanilla routines it still uses; the game's
data it touches has records {pointer, game RVA} 0x10 apart (the no-damage switches at .data 0x704C20 / 0x704C30), so
a RIP-relative load of the record's pointer finds the code that reads or writes a game global. Its export table
(pefile's DIRECTORY_ENTRY_EXPORT) names 763 of its own routines, the `.maho` targets among them
(ApplyWideTimedStatEffect, SelectExpansionMagicAffix, CastAmplifyDamage, AddWideUnitStat, ...), and two by ordinal
only: 100 (0x1CE910, its init) and 108 (0x1CEF40, a game's load). Its console commands are a table of {name, game
RVA of the handler, arguments, description} (`killme` 0x411E70, `god` 0x410A90).
