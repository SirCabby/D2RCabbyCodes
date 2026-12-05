# What runs when

What runs at every frame, at every server frame and on the plugin's own threads, what it cost, and the log's writer
thread (the rule: CLAUDE.md, "Nothing looks at every frame for what an event announces").

What runs when (asked 2026-09-28: what runs at every frame while playing, and whether an event can stand in for
it). Three paces: the game's frames (the UI callback, the UI message listener and the present hook, all on the UI
thread under Proton), the server's frames (the tick, 25 a second) and the plugin's own threads.
- What it cost, from the run of 2026-09-28 (the DEV build, which `make install` installs) and from the building
  blocks timed under the game's Proton (GE-Proton11-1, a throwaway prefix): a read of a flag 1.5 ns, a guarded read
  2 to 6, InterlockedExchange 6, a critical section 11, GetTickCount64 1.5, QueryPerformanceCounter 53, snprintf 54,
  IsWindowVisible 96, GetClientRect 119, GetCursorPos 220, SetEvent 186, GetForegroundWindow 4,200 (a call to the
  wineserver); an ImGui frame without a renderer 1 us, 2.5 with 50 bars. So every look that was made at every frame
  (the map reveal's walk from the player to its level, the automap's and Show Items' state, the preset lock, the
  swap chain's description and the window's visibility at a present) came to under half a microsecond a frame
  together, 0.007 % of a core at 144 frames a second: not what was felt. What was: log lines, 5 to 9 ms each, on the
  UI thread. The DEV log of UI messages wrote 2,000 of them in the run's first 150 s, up to 108 in one second (more
  than half of that second), the health bars' counts one every three seconds of a fight, every level change its
  event line, every area its map reveal line.
- The log (log.cpp): a thread of the game hands its line to the writer thread (a formatted copy into a queue, some
  0.4 us) and goes on; the writer writes them in their order, and a line written 250 ms or more after it was made
  says by how much ("(made N ms earlier)"). Written at once, by the thread that made them, after whatever waits:
  the plugin's own threads' lines (the worker, the watchdog, the DEV poller), warnings and errors, and every line
  with `trace = true`, which is what to set when a crash is looked for (the last lines before it are then in the
  file, and the frames wait for them as before). 8,192 lines may wait; more are counted and left out.
- The log's switch and its level (asked 2026-09-28: "an option in imgui to enable or disable logging", then "a
  dropdown to select the level of severity to print (pick the least critical type to allow and include more
  critical than that)"; the panel's Diagnostics section: the checkbox Write the log and the dropdown beside it,
  Information / Warnings / Errors; `logging` and `log_level` ("info", "warning", "error") in the TOML; `cabbycodes
  log on|off` and `cabbycodes loglevel info|warning|error`; on and "info" unless the file says otherwise). On as
  installed (asked 2026-10-22: "turn logs on by default", after a customer's "not working" report came with no
  plugin log; it had been off from 2026-09-29, asked as "disable the logging by default on a new install"): the
  shipped TOML, which the loader writes at the plugin's first load, and the default for a file without the key
  both say true (tests/test_config.cpp holds the shipped file to the defaults); an install that has the key keeps
  its own, so the installs of 1.0.0 to 1.2.0, whose shipped file says false, stay off until switched on. The
  level is the least severe kind of line that is written, the more severe are written too; switched off, none is.
  A line that is not written returns before it is put together (2 ns). Written whatever is chosen: what is asked
  for by name, made inside a LogAlways (the console's perf outcome and dropcheck, a DEV command's lines), and what
  the log says of itself ("log: switched off ...", "log: switched on - ...", "log: from here on warnings and errors
  are written", and at a load one line when it is off or takes less than everything, "CabbyCodes vX: the log is
  off (logging = false) ..." or "... the log takes errors only (log_level = "error") ..."), so a log that ends,
  never begins or has gaps says why. The settings are read before the first line for that. A line that is
  written only the first few times (log_first, log_once, with the line's kind: the drop sessions, the affixes,
  the unit seeds, a tome's charge, a key, the wear, the item level; of the warnings the tables of another size,
  the forms that came out otherwise, the treasure classes not worked out) does not use its count up while it
  would not be written, so those lines come once the log takes them; what the plugin found at the game's start
  (the sites, the hooks) was never made and needs another start. plugin.cpp tells the log when either changes
  (the switch is a cheats::Kind like the others, kLogging; the level a number of cheats', like the exit method).
- DEV logs that came by the frame are bounded whatever the log costs: a kind of UI message (target, command, text)
  is logged the first two times it is seen, the two that come every frame never (with trace every message as it
  comes, repeats collapsed, 2,000 at most); the health bars' counts six times a game and the side panels four
  (with trace as long as they change); the mana cost four times.
- The UI callback (the pump, once a frame): the health bars (see Health bars); a preset to save (a flag); the map reveal
  and the automap and Show Items, each behind gate.h: a flag set by what happened, then the work - the map reveal from
  frame to frame until its area is done (gate::Work), the automap and Show Items in the frame after and once more 150 ms
  later (gate::Looks) - and a look once a second for what nothing announced. The pump still asks the loader for the next
  frame's callback at every frame (the health bars need it; `perf` times what that costs).
- The UI message listener (three or four messages a frame): the two that come every frame are told apart by their
  first letter and a comparison, the rest by target.
- The present hook: the game's swap chain and its window are found once (GetDesc and IsWindowVisible were asked at
  every present); a frame with the health bars alone sets the window's size and a time step itself and leaves out
  the Win32 backend's input (the foreground window, the cursor, the key states: the panel's needs); the back buffer
  index comes from the IDXGISwapChain3 asked for once. Nothing is drawn, and no ImGui frame made, without bars or
  the panel. The presents a second are no longer counted (nothing read them). With the panel up and the mouse over
  it, GetCursorInfo once a frame (whether the game shows a cursor of the system's: The mouse cursor over the panel,
  notes/overlay.md).
- The area names with their levels (the level-name hook, at every frame the automap is open): put together once per
  name, difficulty and table read, then compared.
- Named enemies on the map (the hook on the automap's marker decision): the game draws its automap at every frame it
  is open (the minimap too), and calls the routine for each unit of the rooms near the player; under the switch a
  monster costs a few reads (its kind and row; a named one its name, the client's hostility test and three drawing
  calls, and its mark kept up to date), and the local player's own call draws the marks of the layer whose monster is
  not drawn itself now (a few: spawn spots, and named monsters left behind) and the exits' names of the area the
  player is in (a few). Nothing when the automap is not drawn or both switches are off. The landmarks, the spawn spots
  and the exits are read in the map reveal's area pass, once per area and act visit (an exit area's border rooms: a
  few hundred reads of their collision maps).
- Rooms filled ahead (the landmarks' rolled shrines): the tick looks at the server player's area when an area or game
  event says so and once a second; while an area is being filled, every server frame: up to 8 rooms built, 2 ms at
  the most, then the game's fill pass fills them in its own frame step; once all are filled, one walk of the area's
  rooms' units. Each area once a game, and again only when a switch asks for more than its last full read brought.
- Chests and items on the map: the automap's draw hook, under the switches, notes each object and item of the near rooms
  the game's pass hands it (a table read and a hash lookup), and at the local player's own call draws the marks of the
  automap's layer, a sprite draw each; nothing when the automap is not drawn or the four are off. The server reads the
  items on the ground of the character's area when the drop core's hook says something dropped (once a server frame at
  the most: a walk of the area's built rooms' units), when an area is entered and when a switch changes; a pick-up is
  the event of the pick-up's call of the item notice. Nothing looks at a chest or an item every frame for whether it was opened or picked up. A
  picked-up item is held off the map until the client has it off its ground: a hash lookup of the client's unit at each
  draw, for a frame or two after a pick-up (nothing while none was picked up).
- The map's marks checked against what the game has (2026-11-09; perf's "map marks checked"): once a second in the
  tick, while Enemies on the map (or an item switch) is on and anything is marked; nothing announces that a mod took a
  monster away. A walk of the game's monster lists (128 buckets, the live monsters: the rooms near you and those built
  ahead, a few hundred) and of the records of the rooms it let go (a few thousand ids in a long game), sorted, then a
  binary search a mark under the marks' lock; for the items, a bucket walk per marked item. Tens of microseconds a
  second, on the server thread.
- The tick was left as it is: 25 a second, a dozen stat reads, the refills and the mirrors that are what the
  switches do, a flag each for the tables, the presets and the terror look (every 5 s: nothing but a shard or the
  switch changes manual terror, and the look is the check that it holds).
- Auto potions (2026-11-07), while a switch is on: in the tick a comparison of the life and mana it reads anyway with
  the least a potion of the kind could give (a dozen rows' arithmetic); only when that could want a potion is the
  running potion's stat list read and the belt's 16 slots walked (and the inventory grid when the belt has none), and
  only while the last count found any. Once a second the belt is counted for the panel. The mercenary is looked at the
  tick after a hit on it (the hit hook's flag) and once a second. A drink is one call of the game's handler; its log
  lines are the first six of a kind. The UI pump reads one flag for the drink sound.
- The watchdog sleeps until it is woken (watchdog::wake: a setting changed, a preset saved or deleted, the game
  left, leaving the game asked for) and looks once a second besides; 40 times a second, as before, only while it
  waits for something by the clock (the loader to take UI work, a remembered change to have held 1.5 s, the exit
  ladder, a sample).
- Looked at and left: the window subclass (every message under the ImGui lock, some 50 ns) and the input the
  overlay clears at every frame the panel is hidden (a button's release must reach ImGui after the panel is gone);
  the DEV command file's poll (four times a second, its own thread).
- `cabbycodes perf [seconds]` (10; 1 to 120) times the pieces in the game and writes the outcome to the log when
  the time is up (the watchdog writes it): runs, the mean and the longest of each, the monsters a walk met and the
  bars it made, the time spent writing log lines kept apart, and the sum for the frames. Outside a sample a timer
  is one read of a flag.
- Not done, as they need something new in the game or a trial in it: the health bars drawn through the loader's
  OverlayService (its frame callback and canvas: lines, rectangles, text; no gradient) instead of a second ImGui
  pass with its own D3D12 command list at every frame with bars, which is now the most the plugin does in a frame
  beside the walk itself; the monsters kept from the client's unit and life messages (hooks) instead of walked; a
  distance cut before the three game calls a monster costs (hostile, life, the point above its head), should `perf`
  show the walk to be worth it (the client knows monsters some two screens around, and all of them are projected).
