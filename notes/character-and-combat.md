# The character, the fight, pets and enemies

Infinite mana, god mode, experience, the damage cheats, a lethal hit settled at its end, the poison cure, cannot be
cursed, the pets (passive, permanent revives), enemies without immunities or affixes, the respec and presets, stamina
and movement speed.

## Mana-cost hook

Mana-cost hook: a naked thunk (`d2rcc_mana_cost_thunk`) forwards rsi and rbx (callee-saved, still the
callers' unit pointers) and the return address to the C++ side, which zeroes the cost when either is the
local player. Guarded reads make a non-pointer register harmless.

## God mode

God mode (2026-09-30; Joshua: "we should hook the methods in the game that decrease player health and negate the
effect. This should not need to be scanning every frame for performance reasons, and we don't need the refill
logic"). Every lowering of a stat goes through D2RCore's four stat writers, and each asks the game's protected-stat
test first (the record); the test is hooked and answers "may not go down" for a player's life (stat 6, unit type 0)
under the switch, else the game's own answer. So a hit's life, the damage an attacker's thorns or Iron Maiden
returns, crushing blow (D2RCore's, from the attacker's item events inside ExecuteEvents, straight to the setter),
poison and burning as the regeneration runs them, Blood Mana's life cost (D2RCore's mana consumption, 0x3DDB50 of
D2RCore.dll, has the game's 0x584E80 inline: state 0x72, then its SetUnitStat) and a skill's life cost all stop there; with life untouched ExecuteEvents marks no kill. The ExecuteEvents hook takes the
rest of a hit on the local player away (strip_hit: poison, burning, chill, freeze, stun, leech, mana and stamina
drain, "always kills") and leaves its damage for the hit's events (thorns, damage taken to mana); FinalizeDamage
still undoes a kill that arrives. Nothing is refilled: life stays where it was and recovers as usual. Nothing runs in
the tick. The test is told only the stat and the unit's type, so every player in a game is kept (offline: the local
one). Which unit a write is about the writer has in rdi: D2RCore's two unit writers keep the unit there (SetWideUnitStat
0x3D9BF0: `mov rdi, rdx` before its test; AddWideUnitStat 0x3D9EE0: `mov rdi, r10`), callee-saved, and a naked thunk
(`mov r8, rdi; jmp impl`) hands it on as a third argument; it is taken for a unit only when it is a plausible pointer
that reads as a player of the local player's id (the server's player and the client's copy both are). The list
writers keep other things there (AddWideListStat the delta, AddWideListStats a list), which do not: for them life is
only kept. A life above its top (Battle Orders ended, an item that gave life taken off) may go down, to the top and no
further (asked 2026-09-30: "the life should be allowed to go down if life is above the current max"): the hook lowers
it to the top itself with the game's setter, on that unit and on the thread writing it (a thread-local guard lets
that write through), and refuses the write that asked, so a hit or a poison tick in the same frame takes the excess
and nothing more; the client's copy does the same as the server's values reach it. The top is the max life stat (7),
which is what the game's max-life routine 0x2F4D20 reads (D2RCore's 0x3D9050 alike). The first four are logged ("god
mode: your life was above its top (1500 > 1200) and goes down to it"). The thunk and a MinHook hook were checked over
the dump (scratchpad harness/thunkcheck.cpp): the impl sees the writer's rdi, rdi survives, and the answers are the
impl's for the player and the game's otherwise. Were D2RCore ever to keep something else in rdi, the unit does not
read as the player and life above its top is only kept (the refusal lines say "no unit in rdi"). Without the
protected-stat hook (its signature, or the check that it
reads the switches ExecuteEvents reads) god mode empties the hits on the player (zero_hit) and says so in the log.
The first four refusals are logged with the D2RCore writer that asked ("god mode: a player's life was not lowered
(asked by the stat writer at D2RCore.dll+0x3D9D1C)"); the console's status counts them.
Why god mode had failed (until 2026-09-30): it held the game's players' no-damage switch from the tick, set once and
remembered, and D2RCore clears that switch at every game's load (the record: no-damage switches), so from a
session's second game on it was the tick's refill of life and FinalizeDamage's undo of a kill.

## Experience at a kill's full worth

Experience at a kill's full worth (2026-10-03; asked as "the experience boost to 1000x still doesn't feel like it's
really that high, I wonder if we're hitting some sort of cap"). Nothing capped the multiplier: PLAYER_AddExperience
caps only the total (at level 99's) and the level up takes any number of levels at once. But what a kill gives a
receiver is worked out first (0x44ECE0): the monster's experience less the level penalty (81 / 62 / 43 / 24 / 5 % from
six to ten levels above the monster; Hell's areas end at 85), times experience.txt's ExpRatio (all of it to level 69,
a quarter at 85, 6 % at 90, 0.6 % at 98), plus the item bonus. So at 95 outside a terror zone 1000x came to less than
a kill's whole worth (all three of Joshua's characters were 99 by then, the mercenary at the top). The kill's worth is
hooked: for the local player or its mercenary under the multiplier it calls its original with the monster's level
taken to be the receiver's (the penalty's table gives two equal levels 256 / 256: the amount as it is) and with the
thread marked; the ratio getter, hooked too, answers 2 to the power of its level-0 shift (1024 / 1024) while the mark
is up. Everything else is the game's: the 0x7FFFFF cap of a monster's experience, nothing at the class's top level, the
item bonus, a hireling's cap of 1/64 of its level's span (its writer doubles the award; the hireling hook's own
ceiling stays), the party split. PLAYER_AddExperience's hook then multiplies the full worth. The first four kills are
logged with what the game would have given ("experience: a kill counts its full worth for you: N (level L against a
monster of level M; the game's own reductions would leave K)"); the console's status counts them. sites.cpp checks
that the routine asks the penalty with its third and fourth arguments, that the penalty's first table entry is the
whole amount, and that both its ratio calls are the getter found; else the multiplier scales the game's own amount.

## Damage cheats

Damage cheats (all in the ExecuteEvents hook, before the original): the damage multiplier scales a hit whose
attacker is the local player or a monster it owns and whose defender is someone else's monster - the damage types
when computeTotals is 1 (resistances then apply to the scaled amounts), the life total when 0, and the per-frame
poison (its stacked sources each, and the record's own remainder beyond them) and burn either way. A scaled type
is capped at INT32_MAX/16: the game adds the types up in 32 bits after resistances, and ExecuteEvents skips a
total <= 0 (0x44D068), so a wrapped sum would do no damage at all. A protected pet (owned by the local player; the merc by flag
0x200) has everything its hit carries zeroed (types, totals, poison, burn, chill, freeze, stun, leech, drains,
"always kills"); FinalizeDamage undoes a kill that still arrives. Cannot be frozen zeroes the chill and freeze
lengths, cannot be poisoned the poison (and a precomputed total loses its poison frame), on hits on the player.

## A lethal hit settled at its end

A lethal hit settled at its end (approved 2026-11-12, notes/approvals.md). A user's log (1.6.0, several other plugins)
had FinalizeDamage refused ("its entry is no longer the game's code"): another plugin hooked it while the worker was
still reading the image, and the loader takes one hook a routine, so Rejuvenation before a lethal hit and Exit before
death, which needed both damage hooks, were greyed. The game does not need FinalizeDamage for this (the record:
ExecuteEvents): ExecuteEvents itself sets the record's killed flag at its end (life below 1 point, or a hit that always
kills) and fires the kill events; FinalizeDamage, which its callers run next with the same record, only acts on the
flag. So the ExecuteEvents hook settles a kill of the local player itself, once the game's code has returned
(hooks_game.cpp hit_end): with the killed flag set, a rejuvenation as if drunk just before the hit (potions.cpp
at_lethal_kill, from the life the hit landed on, read as it came in), the flag cleared when it saves; else, under exit
before death, the flag cleared, life to 1 point when below it, and the exit asked ("a lethal hit was stopped at 1 life
at its end"). A melee hit (its total in before ExecuteEvents) is still met before it lands, as before. Nothing between
ExecuteEvents and FinalizeDamage undoes that: their callers pass the arguments, write the combat text, or (four of
them) set the killed flag again from a life of 0, which a settled kill no longer has. FinalizeDamage, when it is ours,
is the last guard: god mode and exit before death undo a kill that still arrives ("a kill reached FinalizeDamage despite
the guards - undone"), a protected pet's too. The one kill that comes to FinalizeDamage without ExecuteEvents is a death
the game delayed while the player could not be interrupted (death_delay, set by FinalizeDamage itself for a killed
record), so with the hit's end settled none arrives there. Without FinalizeDamage god mode and the pets go without that
guard (logged at bind). A hook refused because its entry changed after the image was read now names what is there
("now a jump to <module>+0x..", or the first byte that differs from the signature), checked over the dump with MinHook
hooks put on after sites::resolve (scratchpad harness entrycheck.cpp, 2026-11-12).

## Poison cure

Poison cure: under cannot be poisoned the tick (not while dead) runs the antidote's cure on state 2: every list the
lookup finds is unlinked (its end callback turns the state off and queues the client update) and freed, at most 64
a tick; the state is toggled off after them if still on. A list still found after its unlink turns the cure off
for the session (it is never freed under the unit).

## Cannot be cursed

Cannot be cursed (approved 2026-09-28): the two curse steps are hooked and return without the original for the local
player under the switch when the state is a curse: a curse skill's step reads it from its context (+0x58), the Cursed
modifier's is its skill's (Skills row 0x42 +0xA2, read through the loader). Nothing is put on, as when the unit is one
the curse does not take. A curse is a States row with curse and curable (curses.cpp reads the rows per bank on the game
thread; three states every game has must have the flags where they are taken to be, else nothing is a curse). The
tick ends every curse that is on the player all the same with the antidote's cure, 13 state tests a tick. The
mercenary and the summons are not covered. Without the curse skill's step (another plugin's hook: the user's log of
2026-11-12; approved that day, "Yes, tick only") the switch still works from the tick: a monster's curse lands and is
ended at the next server frame (1/25 s), the panel saying so under the switch ("a curse lands for a server frame, then
ends ..."); the Cursed monster modifier's step is hooked on its own (it went in only with the other until then).

## Passive mercenary and minions

Passive mercenary and minions (approved 2026-10-01; asked as "add a new cheat that turns merc and minions passive so
they don't attack enemies"; Joshua chose the enemy test gate over a stand-still design (the dispatcher handing a
passive pet's tick to the idle tactic: one hook, but the pets would stay where they are), and two switches; the
panel's Cheats section under the Invincible two, `passive_mercenary` / `passive_minions`, the console's `passivemerc`
/ `passiveminions`). How a pet comes to fight (the record: AI dispatcher and the rows after it):
- every monster's AI tick goes through one dispatcher (the AI think event), which finds a target first for the AIs
  whose table entry asks for one (target mode 2: the hydra, the shadows, the raven, the vines) and then runs the AI's
  own routine, which looks for targets itself (the mercenary's, the necromancer's pets', the Druid's, the Assassin's,
  the Warlock demons' new AiPet code);
- every way they find one asks the enemy test (0x492790): the unit searches through their filters (the AI's own two
  enemy checks end in a jump to its first stub), "what my owner fights" (the necromancer's pets and the Druid's search
  around their owner; the raven takes the player's own target), the Warlock demons' and the Shadow Master's own
  filters;
- the one other way is the target kept on the monster (its kind at monster data +0x44), read through one getter. Attract
  and Confuse set it on hostile monsters only (by alignment, or the caster's enemies); on a pet a summoning skill's
  spawn helper and an AI mode's init can set one, and the Warlock demons' AI keeps there the target it took and reads
  it back at its next tick.
So the dispatcher is hooked: for a monster the local player owns whose switch is on (the mercenary by its flag, any
other by the minions' switch: summons, revives, traps, hydras, the demons) the thread is marked for the length of the
tick (a thread-local, with a global count of marks up so that a question asked while none is goes straight to the
game). The enemy test and the kept target's getter are hooked: while the mark is up the test answers "not an enemy"
where the game says enemy, and the getter "none" (each calls its original first, the counts of what was refused
kept for the log and the console). Nothing is written and nothing of the game's is called but the originals. A tick
inside another (none is known) gets its own mark and puts the outer one back. What the pet does without an enemy is
its AI's own: it follows its owner (catching up when left far behind), buffs (the demons), and the vines eat corpses
near their owner (a corpse search of their own, no enemy asked). What is outside an AI tick is untouched:
auras (Holy Freeze, Holy Fire, the spirits'), thorns, the hits the pets take (they do not hit back), the player's own
skills and curses (0x48E460's other callers), an attack whose mode was set before the switch went on. Traps and
hydras (minions by the rule) do nothing; a Death Sentry's Corpse Explosion goes only for a corpse beside a target it
found. A side effect known: a revived Overseer's filter (0x5C2700) counts "no enemy" monsters of its minion type as
its own to whip, so a passive revived Overseer would whip hostile Act 5 minions; no other pet AI reads the test that
way (mode 3's ally filter is only Baal's throne's).
sites.cpp finds the dispatcher, the enemy test, its two entry stubs, the AI's enemy check and the kind's getter by
signature (each once), and checks that both stubs jump to the test and that the AI's enemy check and the routine
right after it each end in one jump to the first stub; without that (or one of the three hooks) both switches are
greyed. Checked without the game (scratchpad harness/, 2026-10-01: the plugin's sites.cpp and mem.cpp over the dump):
110 of 111 sites usable (the unit lookup has its two copies), the five once each, the check passing.

## Permanent revives

Permanent revives (approved 2026-10-02; asked as "add a cheat so that necromancer revived minions don't time out and
stay until death"; Joshua chose the timer dropped over a timer held while the switch is on, and Revives only over the
same timer's Decoy and Reanimate As as well; the panel's Cheats section under Passive minions, `permanent_revives`, the
console's `revives`). How a revive ends (the record: killself timer and the rows around it): Revive raises the monster
with the killself monster mod and puts an event at the cast plus its calc2 (4500 frames, 180 s); the event runs the
mod's timer, which for a pet whose owner is a player takes it out of the owner's pet list and kills it.
- the timer is hooked. For a live monster the local player owns that is in its pet list of Revive's pet type, under the
  switch, the original is not run. The event is freed all the same (the executor frees it after its handler, as it
  does a frozen monster's), so nothing ends the revive any more: it stays until it dies, the game ends (pets are not
  saved), or the game's limit (petmax, one revive a skill level) makes room for a new one, the oldest first;
- which list: the game's own pet lookup, the first question of the pet removal the original would make next, asked
  with the player (the tick's local server player) and the monster's id. Revive's pet type is its Skills row's +0x112
  (the byte its do-function registers its pets under), read through the loader on the game thread from the tick, per
  bank: 6 in 3.3. A Decoy (8) and a Reanimate As monster (in no list: 0) end as the game has them, and so does every
  monster that is not the local player's;
- switched off: a revive whose timer comes from then on ends as always; the ones it kept have no timer left and stay
  until they die.
Nothing is written, and nothing of the game's is called but the lookup and, for every other monster, the original.
sites.cpp finds the timer and the lookup by signature (each once) and checks that the timer's pet removal (the call
with its kill flag, `mov r9d, 1`) asks the lookup first; without that, or the hook, the switch is greyed. Checked
without the game (scratchpad harness/, 2026-10-02: the plugin's sites.cpp and mem.cpp over the dump): 112 of 113 sites
usable (the unit lookup has its two copies), both once, the removal 0x4FFD30, the hook's expected bytes 95.
tests/test_revive.cpp holds the rule, and every summoning skill's compiled +0x112 to its pettype.txt row (37 skills;
Revive alone "revive", 6).

## Enemies without immunities or affixes

Enemies without immunities or affixes (approved 2026-10-06; asked as "add a new cheat to remove enemy immunities, and
another one to remove all enemy affixes"; Joshua chose an immunity counted as 0 % (over 99 %, which -enemy resistance
and Conviction would then break, or 75 %), and the champion types kept; the panel's Cheats section under Permanent
revives, `no_enemy_immunities` / `no_enemy_affixes`, the console's `noimmunities` / `noaffixes`).
- Immunities. A hit's damage goes through the game's resistance step once per damage type (the record: resistance
  step; D2RCore wraps it and calls it first): the defender's resistance (the total: base, items, states, curses) goes
  to 0x44F6D0, its answer to the pierce, which a monster's resistance of 100 or more ignores, and the damage is taken
  off: none at 100. 0x44F6D0 is hooked: its original runs, and for a monster defender (the step's context says so: no
  player, no hireling) that is not the local player's, under the switch, an immunity (the total at 100 or more, or the
  base at 100 or more, which a curse may have brought below) gets an answer of at most 0: what a curse or Conviction
  took it below 0 stays. The pierce then applies as on any monster (enemies.h resistance). The chill, freeze, poison
  and burn lengths are damage types of their own, so a cold immune is chilled and frozen, a poison immune poisoned.
  Nothing of the server's is written. The hover's "Immune to ..." is the client's own sum (the record: client monster
  resistances): its copy of the resistances (the MonStats row of the difficulty, set at its monster init and class
  change, plus the resistance affixes its own handlers add), less your Sunder Charm's stat, at 100 or more. The client's
  mod loop runs right after it has them (its init's last step, the class change, packet 0x57) and is hooked: after it,
  for a monster that is not yours (not the mercenary flag's, not in the client's pet list as the local player's), each
  of the six of 100 or more is set to 0 in the client's copy (enemies.h displayed). The first version (2026-10-06) left
  the hover alone, and natural immunities stayed listed. A monster the client already had when the switch went on keeps
  its line until the client makes it again (it does as monsters leave and come back into range).
- Affixes. An affix is a MonUMod row with a unique pick weight, enabled (3.3's thirteen; read through the loader on
  the server thread the first time a bank is asked, again a second later when it could not be). A monster gets one
  three ways (the record: monster mods, monster mod test, monster mods run): rolled into its list by the game's roller
  (0x49E160: a random unique's in its maker 0x499880, a champion's type, a Herald's through D2RCore's ordinal 1164,
  which adds D2RCore's Herald modifiers from its own roller) or the super unique maker's extra ones, or a terror zone's
  mod, each roller asking the mod test of every candidate; written in by a maker itself (a super unique's three; a saved
  monster recreated, 0x505D70 -> 0x49AF30, from its record), then the makers run through one routine; or added one at a
  time. All three are hooked: for a monster that is not the local player's, under the switch, the test says no to an
  affix (the rollers then pick another, or nothing), the run takes the affixes out of the monster's list before the
  makers (the rest kept in order, the tail zeroed: enemies.h strip_affixes), and the add is not run for one. So no affix
  is in the monster's nine mods, its maker never runs, the client never names it, and the minions a unique's maker makes
  (0x49EAD0, before its run) copy none. The first version (2026-10-06) hooked the add alone, and every unique kept its
  affixes.
- A unique's, a super unique's or a Herald's list (kind 8, 2 or 0x200) is never left empty when it had affixes or a
  roller was refused one for the monster (a thread-local note from the test, taken at the run): it keeps mod 13 "rage"
  (enemies.h keep_placeholder). The monster packet sends a
  monster's kind (unique, super unique, champion, minion, Herald) only when its first mod is not 0 (0x49AAE0, its one
  test), and the client's mod loop, which names a unique (base mod 1), returns at once for an empty list; every unique
  the game makes has a mod, the Ancients and Nihlathak in Normal aside (super uniques named by their own monster class,
  left as they are: nothing was refused them). The second version left such lists empty, and those uniques reached the
  client as plain monsters while the map, reading the server, still marked them. Mod 13 does nothing on either side:
  no server maker (checked at bind in the maker table read from the run's `lea r14`), no client handler (the client's
  table, read from its mod loop's `lea r15`, checked too), no event routine (the records 0x2396210), no affix text
  (0x1CDD580), no compare against it in any of the 36 routines that read a monster's mods; 3.3's data gives it to no
  monster (tests/test_enemies.cpp). Mod 1 was looked at and left: a saved unique recreated has its name seed restored
  between its base mods and its run, and mod 1's maker would draw it again (another name). A champion's type, a unique's base mods (name,
  life, light, level), the skills' mods and the death effects stay. No skill adds an affix id to a summon (the
  summons' sumumod 32, 33, 42; SpawnUniqueMod hidedead), so a summon whose owner is set after its mods loses nothing.
  Monsters made before the switch went on keep theirs; with named enemies on the map an area's monsters are made as
  it is entered.
sites.cpp finds the step, the routine, the add, the test, the run and the client's mod loop by signature (each once),
checks that the step's first call, right after it reads the defender's resistance, is the routine hooked (else the
immunities' switch is greyed), reads where a monster keeps its mods from the getter the run calls first (else the
affixes' switch is greyed), and the two maker tables (the server's from the run, the client's from its loop). Without
the client's loop the hover keeps listing immunities. Checked without the game (scratchpad harness, 2026-10-06: the
plugin's sites.cpp and mem.cpp over the dump): 129 of 130 sites usable (the unit lookup has its two copies), the six
once each, the check passing, the mods at data +0x20, the tables 0x2395FE0 and 0x235AE80 with nothing at 13 (Fire
Enchanted's maker at 9, the resistance maker and the naming handler where the record has them), the hooks' expected
bytes 99, 94, 65, 91 and 92. tests/test_enemies.cpp holds the rules (the strip, the placeholder, the hover's) and the
compiled MonUMod rows to monumod.txt's upick columns, mod 13 among them.

## Character

Character: the Esc menu pauses a single-player game, and the tick (every server frame) does not run while it is
up; the UI callback does. So a save is taken by the UI pump from the client's copy of the character (base stats and
the skill list: own skills of the class, base level > 0), the tick only as a fallback (both read one flag while
nothing waits); a respec or a load waits for
the tick, and the panel says it happens when the menu closes (with a Cancel). Load = the reset, then attributes
(str, dex, vit, ene up to the preset's base values) and skills, in passes until nothing more can be spent
(prerequisites unlock across passes).

The points are spent as the server's handlers of the client's requests (0x3A / 0x3B) spend them, a point at a time
through the routines they call, with the skill handler's tests before each skill point and its refreshes once a point
went in (the record: spend points). Until 1.6.2 the plugin handed the game's handlers a request of its own making (5
bytes: opcode, id, extra points); D2RLoader 1.4.0 fills those handlers with int3 and runs its own, so under it the
handlers were NOT FOUND and a preset could not spend a point ("point spenders MISSING", a user's log, reproduced
2026-12-05). The loader's handlers call the same routines in the same order, and those are live under both loaders, so
from 2026-12-05 the plugin calls them itself, under every loader (approved that day: one way for both). The one thing
a handler reads that the plugin reads through the loader instead is the most points a skill takes: the Skills row's
maxlvl (+0x184; 20 for 0 or less), read once a load for each of the preset's skills (character.h; the compiled rows
against skills.txt in tests/test_presets.cpp). A preset is spent as the game would have spent it from the skill tree:
nothing passes a test the handler would refuse.

## Stamina

Stamina is stat 10 (max 11), refilled on the tick on both the server unit and the client's mirror (the client
decides when it stops running).

## Movement speed

Movement speed: the bonus goes in the player's base velocitypercent (stat 67), so a skill's or a state's own (in
their stat lists) and gear's faster run/walk stack on top; the client's mirror gets the same base from the tick. The
game sets that base to 100 for each game's character, on a new unit (the record: a character's stats for a game), and
offline the player's id is 1 in every game. So the tick keeps what it wrote and the game's own base under it
(movespeed.h): a base that is not what it wrote, or another unit, is the game's own, and the bonus goes on top again;
a lowered bonus comes off the game's own base. Until 2026-10-02 the id said whether the bonus was in (Joshua: "after
exiting the game it went back to normal speed, then if I reduced the value back to normal speed it made me even
slower"): the next game's character never got it back, and 0 then wrote 100 - 100 + 0, a base of 0.
