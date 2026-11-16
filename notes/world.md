# Towns and terror zones

The home town (portals and a death's wake across acts), all areas terrorized, and how D2RCore makes Heralds.

## The home town

The home town (approved 2026-09-28 as the town a town portal leads to; the wake 2026-09-29, Joshua: "the town
portal cheat is meant to act as the player's hometown or base. This should also be the location they show up when
they die"; the panel's Quality of life, `home_town` 0 .. 5, the console's `home`). The pair maker refuses a pair
across acts and a use moves inside one act, so:
- the cast hook marks the thread (the portals made inside are a scroll's or tome's of that player, not a quest's or
  a traveller's);
- the town end maker's hook, inside a cast of the local player for a portal of class 0x3B whose destination is its
  act's town, hands the original the home town instead (hometown::chosen_act: only a town whose waypoint the
  character has, 0x3D6930; never the fifth in the classic bank), its act made first with 0x48AA50 when the game
  has it not. When the portal made stands in the level asked for, the portal beside the player is told that it
  leads there (D2RCore's setter): the partner getter looks for the other portal in the act of the destination, and
  the client shows the destination's name. A portal the game put elsewhere itself (Tal Rasha's Chamber) is left;
- the use hook acts on a portal of class 0x3B whose destination is a level of another act than the one it stands
  in: what the game would refuse is refused (not open, the user dead or just through a portal; never the
  original, which would move the player as inside one act), the act made if it is not there, then the move to that
  act's town (0x488180, spot 0xB). Towards the town that is the trip: the town end stands at that spot. Back to the
  field the original runs after it, in the right act now: the move to the portal, the quests told that the town
  was left, both portals taken away as for any owner coming back. A move that did not arrive (the level the player
  stands in is of another act) refuses the use;
- the wake hook (the server's handler of a dead player's request to go on) notes whether the local player is in
  its dead mode (0x11, read from the handler's own test), runs the original, which makes the player whole and moves
  it to the town of the act it died in, and then, for a player that was dead, is alive now and stands in its act's
  town, makes the move to the home town when that is another act's (the act made first; 0x488180 with the spot the
  handler's own move has, 0: where a game that starts in that town puts the player). It is what a waypoint taken
  right after the wake would be: a player alive and in a town, moved from inside a packet's handler. A hardcore
  character is left dead by the game, and nothing is done. The body lies where the player died; a portal open to
  the home town stands there and leads to where it was read;
- the client's hook (UI thread, reads only): the client's test whether it goes through a town portal ahead of
  the server answers no for a portal whose other end (the level the server told it, unit +0x1BE) is of another act
  than the level the portal stands in, whatever the switch says (such a portal may stand from before it went off).
  The client then sends the ordinary request and the server's packets move it: the act let go, the other made, the
  rooms, the place. Without it the first trip back crashed the game (Joshua's run, 2026-09-29: home the Rogue
  Encampment, a portal read in the Outer Steppes; the way to town worked, the blue portal's use stopped the game
  2.5 s after the loading screen went): in a town the client makes the room at the portal's other end in the act
  it is in, and Act 1's map has no level 104 (see the record: the level of a DRLG). Outside a town the client makes
  no trip of its own, which is why the way to town worked. The three server hooks go in only after this one.
Not done for the trip to the town: the portal's flags (| 5) and the 3 s of just_portaled, which only the original
sets. The towns and every level's act are read once per bank from the loader's ActInfo and Levels rows (they must
name a town with a waypoint for every act, the waypoints rising). The tick publishes the towns reached once a second
for the panel. The town a game starts in is the game's own (the character list's act). The panel has the picker,
its (?) and nothing under it (Joshua, 2026-09-29: "remove all the text below the town picker to explain it"): what a
choice comes to is in the (?), a town not reached is marked in the picker's list, the counts are in the console's
status.

## All areas terrorized

All areas terrorized (approved 2026-09-27; it replaced the zone lock, a DesecrateGetCurrentScheduledZone hook that
answered with one chosen zone): the tick, under the switch, looks from a game's first second and then every 5 s. If
the game has terror zones (0x488C70), the zones are each manual group's zone of the config for now, then each
rotation zone with a level none of those covers (the Moo Moo Farm); a zone with a level that has a runtime (the
game skips a level without one) but no manual entry, listed or queued, is applied (game, zone, 2) and the clients
told (0x4F22C0), as a shard's use does, one update per zone as one per shard; a zone applied 4 times in a game and
still short is left alone (a warning). The rotation carries on underneath: its levels wait in the queue behind the
manual ones (the Moo Moo Farm's too, applied as manual from the rotation's own zone record). Switched off in a game it
terrorized: 0x488DF0 (game, 2), then the resolver's zone applied again (game, zone, 1) and the clients told - what a
rotation does with its own kind, which also rebuilds D2RCore's Herald state (only its apply does). sites.cpp names
the four routines from the shard's use and checks them against the job's calls, and checks the layouts terror.cpp
reads (the config's groups in the pick; the game's lists and level runtimes in the removal and 0x489C10).

## Heralds are D2RCore's

Heralds are D2RCore's, not the game's: the exe parses only the old token fields (chance_to_gain_herald_token,
max_herald_tokens), which 3.3's desecratedzones.json does not set; D2RCore reads its zone_chance_* tier curves and each
level's zone_data_id group and zone_completion_weight ("3.2 config"). Only RotW Hell has tiers (5). On every monster
death (D2RCore 0x2B41E0) an eligible kill (the Desecrated state 0xBD, counted for kill progress, not a critter, Herald
or minion, not NoXp/NoTreasureClass or MonStats CannotHerald, a level with desecrated runtime (+0x2E8) and in D2RCore's
level map) takes its group's completion (0x2BE940: weighted mean over the group's levels of rooms activated / rooms
(D2RCore's per-level room count, a levels.txt override or the level's own) x killed / populated (runtime +0x2D0 /
+0x2CC)), minus the group's completion at its last Herald, and rolls tier curve + base (0 in 3.3): shift + asymptote /
(1 + e^(-slope (progress - midpoint))), in percent per kill. Positive from about 52 / 43 / 43 / 30 / 6 points of
progress for tiers 1..5, up to about 3.9 / 2.9 / 2.9 / 2.5 / 2.35 % at 100. Accepted: a spawner at once when the killer
is in that level (else queued until a room change), the group's mark set to the current completion, and the game's
tier (+0x1A5C4, 1 from the game's creation, 0x4034C0) + 1 up to the max; nothing lowers it but the debug commands.
D2RCore's apply wrapper rebuilds its level map and zeroes its counters but keeps the group records (their marks) and
the room counts, and the kill counters are the level runtimes', so re-terrorizing (a rotation, a shard, this switch)
resets nothing: a group's Heralds are limited by its own progress, one or two at low tiers, more at tier 5. Levels
without a zone_data_id (20, 45, 50, 73, 132) never roll above 0. D2RCore's debug mode (loader console `debug_mode`)
has a Desecrated Zones panel with all of this per group.
