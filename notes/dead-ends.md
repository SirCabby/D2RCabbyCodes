# Dead ends

What was tried and given up, and why. Read it before a design is made again.

- Rolling a drop again until the loot filter shows one, and the longer search for elites (2026-09-28, a day): under
  a strict filter one roll in 100 is a keeper, so a kill cost thousands of rolls and still came out short or empty
  (the patience, the 30 ms). Joshua: roll only among what the filter allows. It is what runs when the plan cannot
  be made.
- Making new items from chosen item seeds (2026-09-27 to 28; see The item seed model): the six loot switches left
  the generator alone and chose both of an item's seeds, found by a search over the 2^32 seeds per kind of item
  (searcher threads, a seeds file, the first item of a kind waiting for its seeds). No save keeps an item's own seed,
  so the search bought nothing a save could show; some kinds have no seed for everything (so they needed other ways:
  a rare made as an imbue, ethereal asked for by flag); and the waits froze the game (5 s a unique with the wait at
  its top). Joshua: only the saved seed matters, and nothing is looked up while playing.
- The seeds that come closest, for an item without seeds that give everything (in for an hour, 2026-09-27): Joshua
  wants every item to have everything its switches ask for.
- Writing an armor's base defense after the game's roll (perfect rolls until 2026-09-27: stat 31 set to maxac in a
  hook on the defense roll): the unit seed a save keeps would not roll the defense the save has. The unit seed is
  chosen to roll the top instead, and the game's own item init rolls it.
- Curse resistance (stat 109) at 100 for curse immunity: the game's own rule, and one stat write, but the rule goes by
  the curse flag, which the shrines' bonuses have too: no shrine would work.
- Hooking the routine that puts a curse on (0x433D20), or waiting for one through D2RCore: its entry is D2RCore's
  jump, and what D2RCore's version calls back in the exe (the curse mask test, the state test for Attract, the stat
  list getters) either has no unit or cannot refuse. The callers are hooked.
- A price of 0 for infinite gold (the transaction cost 0x36F0B0 is asked by client and server alike): the buy handler
  refuses a price of 0.
- Buying without holding the price: the test is inline in each of the five handlers, on stats read through D2RCore's
  getters. It would take a hook on every handler that lifts the gold for the length of the call. Not asked for.
- A town portal across acts through the pair maker (0x432CE0): it answers 0 when the destination's act is not the
  room's. The town end maker is handed the other town instead.
- A portal into another act with hooks on the server alone (2026-09-28 to 29): the client goes through a town
  portal ahead of the server when it stands in a town, in the act it is in. What the server does was never
  reached: the game stopped at the click. Whatever is made to lead across acts needs the client's side looked at
  too: what the client does before it asks.
- Waking in the home town by handing the wake's own move another town (a hook on the move to a level that looks at
  its caller), or from the tick once the player is alive again (no hook at all): the first changes acts while the
  player is still in its dead mode, the second from inside the units' update, and the game does neither anywhere.
  The wake's handler is hooked and the move made after it, as a waypoint taken at once would make it.
- A superior item's kind without a new hook (2026-09-29, read, not built): by the item's seed (its RNG set in the
  quality step's hook so that the step's first roll comes to the kind), but a failed magic step seeds the item again
  before the superior step, and choosing an item's own seed is what was given up (see The item seed model); by a
  top-up after the step (the missing property applied, the file index changed), but a weapon that came with attack
  rating and durability cannot be given enhanced damage in place of one of them. The step's test is hooked, and the
  step picks the kind itself.
- The quest's flag lifted for the length of the service handler's call (a hook on 0x4FC230 that sets "a reward
  to be had" and puts the quest's two bytes back after): the handler's first pass saves every character with the
  reward marked used, so the save would say so of a reward the character never had, until the next save. The
  quest is taken out of the NPC's record instead: no first pass, no save, no quest record touched.
- A hook on the quest record's getter (0x325C50) that answers for the handler's and the menu opener's call: 1,546
  call sites on both sides of the game go through it, and the handler's first pass sets the flag again after its
  save, which would then be in the record for good.
- A hook on the NPC table's getter (0x3971A0) that hands the handler a record of the plugin's: its first ten bytes
  hold a RIP-relative `lea`, and nothing is gained over the byte.
- The loader's `PatchWrite` for the NPC record's byte: a patch is for the session, and a switch is to work, and to
  stop working, while playing.
- Looking the local player up in the global server unit table (never there).
- The player's id as what tells one game's character from the next one's (movement speed until 2026-10-02): offline
  it is 1 in every game. What the tick wrote, read back from the unit, says whether its bonus is still there.
- Taking the looks made at every frame for what slowed the game (2026-09-28): together they were under half a
  microsecond a frame. The log lines were the cost, 5 to 9 ms each on the thread that draws the frames, the DEV
  build's most of all (see What runs when). Time a thing before it is rebuilt: `cabbycodes perf`.
- A log of UI messages that collapses repeats of one message: the ones that come every frame alternate (the
  pointer, the hover bar), so none repeats and all are written.
- The item level from the name hook alone: for an item without ShowLevel the server sends the client a placeholder
  level 1, so every name would read (1). The writer patch is what makes it work.
- Colored uber keys and better rune visibility as display options (added and removed 2026-09-27): they need the
  sprites of edipo2s's ColorUberKeys and of Sandman's / park0n9's Better Rune Visibility, which may not be shared.
  Do not bundle another mod's assets.
- `runOnUiThread` from `LoadPlugin` (refused); `PatchCallRel32` into plugin code (contract forbids it).
- 0x550C20 / 0x5343EE / 0x545530 / 0x588B00 as the experience award (level-up utilities, hireling paths,
  kill handler); the award is 0x44F2E0.
- A tick-only mana refill: the client predicts the cost and the server never sends a correction, so the
  orb dipped. Zeroing the cost on both sides fixed it.
- D2RMM 1.9.2 (native Linux) Run Game with `waitforexitandrun` while Battle.net is open: hangs in
  `wineserver -w`. The stock D2RMM cannot install plugins; D2RMM for D2RLoader can.
- The item flag 0x80000000 (Roll returns max for it) as a perfect-roll switch: it marks the game's display items
  (tooltips, socketing rules, ethereal without durability). The debug quality switches 0x2AA6A6C..72 force every
  quality (uniques included), so all superior uses the quality step instead.
- A per-item hook on 0x444680 for the drops: the drop core's own output array gives the items.
- The ExecuteEvents hook up to 0.1.0 declared four arguments, so its "damage record" was the computeTotals int in
  r9 (0 or 1): its body never acted, and the original only got the real record because the compiler tail-jumped.
  Fixed; god mode ran on the native switch and exit before death on FinalizeDamage, so nothing visible changed.
- Setting the players' no-damage switch once and remembering that it is set (god mode until 2026-09-30): D2RCore
  clears it at every game's load. Then, for a day, reading it and setting it again at every tick and hit, with the
  life refilled and watched at every tick: it held, but it looked every frame, and Joshua asked for the routines
  that lower life to be hooked instead. The protected-stat test is.
- Toggling the monsters' no-damage switch (0x2AA6201) around a pet's hit: SetUnitStat (0x2F7DF3) and two other
  stat routines read it on every thread, so the client could drop a monster's life update in that window.
- A separate server path for casting a tome's skill from the skill bar: the book skills' function (entry 113 of
  the skill function table 0x238EA00, dispatched by 0x435520 through Skills+0xA0 -> +0x36) is 0x584B60, which only
  tells the client (0x47F520) to use the item; the client then sends the ordinary use request, like the TP hotkey
  (0x119B60) and the inventory. No skill module debits a book.
- The system's arrow over the panel, set at WM_SETCURSOR (2026-10-01 to 2026-11-07): the game sets the system's
  cursor at every frame (the record: the game's cursor draw), so the arrow lasted only until its next frame and came
  back at each mouse move, a flicker (Joshua: "there seems to be a mouse flicker when the imgui window is open").
  The cursor over the panel is the game's now (notes/overlay.md, The mouse cursor over the panel).
