#pragma once

#include <cstddef>
#include <cstdint>

// The game routines the cheats use, found by byte signature in the decrypted
// D2R.exe image - never by a fixed address. The RVAs recorded beside each
// signature are where the D2R 3.2.92777 / 3.3.93847 research (RuffnecKk, MIT)
// found the routine; they only seed the log's "moved by" column.
namespace d2rcc::sites {

// D2RCore (the loader) itself patches the first 6-10 bytes of the stat helpers
// with a jump into its own extended-stats code, so their signatures start past
// that patch (Spec::offset) and they are only ever called, never hooked.
enum Id : int {
  kGetUnitStat = 0,      // STATLIST_GetUnitStat (unit, statId, u16 layer) -> int32
  kSetUnitStat,          // STATLIST_SetUnitStat (unit, statId, value, u16 layer)
  kAddUnitStat,          // STATLIST_AddUnitStat (unit, statId, delta, u16 layer)
  kGetUnitBaseStat,      // STATLIST_GetUnitBaseStat (unit, statId, u16 layer) -> int32
  kSetEvent,             // EVENT_SetEvent (game, unit, eventType, frame, customId, customParam, arg7)
  kExecuteEvents,        // SUNITDMG_ExecuteEvents (game, attacker, defender, D2Damage*): applies the damage
  kFinalizeDamage,       // SUNITDMG_FinalizeDamage (game, attacker, defender, D2Damage*): status, mode, death
  kPlayerStatRegen,      // D2GAME_PLAYER_ApplyStatRegen (game, unit, a3, a4): every frame per player
  kDeathHandler,         // (game, player, killer): the gold penalty and the experience loss
  kClientGetLocalPlayer, // CLIENT_GetLocalPlayer (dataContext) -> client unit; also names the client unit table
  kGetUnitByIdAndType,   // (id, type) -> unit; two copies, one per unit table (client and server)
  kIsOnlineState,        // CLIENT_IsOnlineState () -> bool
  kPlayerAddExperience,  // PLAYER_AddExperience (game, player, level, amount): every experience gain
  kHirelingAddExperience,  // (game, player, hireling, its level, amount on the stack): the mercenary's gain
  kGetManaCost,          // D2Common_SKILLMANA_GetManaCost (dataCtx u8, skillId, level) -> cost in 256ths
  kManaCostServerCall,   // the call to it inside D2GAME_SKILLMANA_Consume (the unit is in rsi there)
  kManaCostClientCall,   // the client's call to it before its own mana check (the unit is in rbx there)
  kDesecrateCurrentZone,  // DesecrateGetCurrentScheduledZone (bool* changed) -> zone record, or 0
  kDesecrateConfigForTime,  // (int64 utcSeconds, bool* changed) -> the config record (zones at +0x250, count +0x258)
  kDesecrateJob,         // () : applies the current zone to every game and tells the clients (called at rotations)
  kTerrorShardUse,       // a Worldstone Shard's use (item-use callback, pSpell 15): its act's manual zone applied as
                         // manual terror; its calls name the terror routines (derived below)
  kClientGetLevelName,   // CLIENT_GetLevelName (u8 dataCtx, levelId) -> UTF-8 name: the automap, the waypoints, the HUD
  kAutomapUpdate,        // the automap panel's update: builds its party text
  kAutomapInfoUpdate,    // the automap's info text (area name, difficulty, version, terror zone), a virtual update
  kWaypointPopulate,     // the waypoint panel's fill: sets each waypoint button's label
  // Health bars: where the game draws above a unit, and who is an enemy (called on the UI thread).
  kProjectAboveHead,     // (unit, float2 offset) -> x | y << 32 in render pixels, or -1: the point above the unit's head
  kIsHdGraphics,         // () -> bool: HD graphics (false in legacy graphics, where the projection does not apply)
  kRenderWidth,          // () -> int: the width the projected points are measured in
  kRenderHeight,         // () -> int: ... and the height
  kIsHostile,            // (unit, other, -1) -> nonzero when other is an enemy of unit (the client's own rule)
  kPanelSideSet,         // (side): records which side panels are open (0 none, 1 right, 2 left, 3 both)
  kUnitListNext,         // the unit hash tables' bucket walk: names the next-unit field
  // Loot: the treasure-class drops, the item generator, the property roll, item creation, the loot filter.
  kTcDropCore,           // TreasureClassDropCore (game, source, killer, tc, forcedQuality, ilvl, skipNoDrop, out, outCount, outMax)
  kItemQualityStep,      // (item, request) -> quality: the item generator's first step, for every freshly made item
  kSocketRollFlags,      // the socket roll's test of the request flags (8 never socketed, 0x10 socketed): checked only
  kPropertyRoll,        // (unit, a, b) -> a value in [min(a,b), max(a,b)]: every property value an item gets
  kCreateItem,           // (game, request, use the request's seeds) -> item: every item the game makes; with the
                         // third argument the unit's seed is the request's +0x58 and the item's its +0x5C
  kLootFilterShown,      // (manager, item) -> bool: the game's loot filter shows the item
  kLootFilterCallPair,   // the ground labels' `call manager; ...; call shown`: names the manager getter
  kUnitGetRoom,          // UNITS_GetRoom (unit) -> room
  kRoomRemovedUnit,      // (room, type, id): tell the clients a unit left the room
  kUnitFreeCollision,    // (unit): clear the unit's collision footprint
  kRoomUnlinkCall,       // the item expiry's call of the room unlink (unit): take the unit off its room's unit
                         // lists. The routine is the one the call names (dRoomUnlink): D2RLoader 1.4 fills the game's
                         // with int3 and sends every call of it to its own (D2RCore's RemoveUnitFromRoom)
  kFreeUnit,             // SUNIT_FreeUnit (game, unit)
  // The property roll's call sites that choose rather than roll a value (call instructions): a
  // skill id (skill-rand), a class (randclassskill), one stat of several, the two property-group picks,
  // and the param a property group's entry names within a range (a skill tab), in each of the three pick modes.
  kRollPickSkill,
  kRollPickClass,
  kRollPickStat,
  kRollPickGroupA,
  kRollPickGroupB,
  kRollPickGroupParam,   // pick mode 0 (every entry), in the group dispatcher
  kRollPickGroupParamA,  // pick mode 1, in the routine of group pick A
  kRollPickGroupParamB,  // pick mode 2, in the routine of group pick B
  kUniqueBitSet,         // the unique generator's `or [game+disp], bit`: names the "dropped this game" bits
  // Consumables: whether a used item is removed (the client's use request and the server's check
  // both ask), and the tome quantity update with the item-use effect's call that takes a charge.
  kShouldRemoveOnUse,    // ITEMS_ShouldRemoveOnUse (item) -> bool: a used scroll or potion is removed
  kSyncItemQuantity,     // (game, player, item, delta): a tome's (or stack's) quantity and its bound skill
  kItemUseBookDebit,     // the item-use effect's `call` to it with delta -1 for a tome (call instruction)
  // Character: the Token of Absolution's reset, and what the server's handlers of the client's requests to spend points
  // (0x3A / 0x3B) call for each point. D2RLoader 1.4 fills the game's handlers with int3 and runs its own, which call
  // the same routines in the same order; the presets spend points through them, a point at a time, as both do.
  kResetStatsAndSkills,  // D2GAME_PLAYER_ResetStatsAndSkills (game, player) -> bool (al); its third call works the
                         // player's items out again (dItemsRefresh), what the attribute handler calls after its points
  kSpendStatPoint,       // (player, stat 0..3) -> nonzero once one unspent attribute point went into the stat
  kSpendSkillPoint,      // (u8 bank, player, skill) -> nonzero once one unspent skill point went into the skill; its
                         // calls name the player's skill (dUnitSkill) and a skill's level (dSkillLevel)
  kSkillClassTest,       // (player, skill) -> nonzero when the skill is of the player's class
  kSkillPrereqTest,      // (player, skill) -> nonzero when the player's level and the skill's prerequisites allow it
  kSkillReqTest,         // (player, skill) -> nonzero when the skill's level and attribute requirements are met
  kSkillsRefresh,        // (player): the player's skills worked out again, and sent to its client
  // Cannot be poisoned: the antidote potion's cure (its item-use callback), per state it cures. Its five
  // calls name the routines (derived below); the site is the first call instruction.
  kCureStates,
  // Infinite keys: the server's key use, which a locked chest's or door's operate function asks for a key.
  kUseKey,               // (game, player) -> int: 1 once it took a key from the inventory, 0 when there is none
  // Map reveal (the client's side, UI thread): a room built for play, and the automap's reveal of a whole room.
  kCreateActiveRoom,     // DRLGROOM_CreateActiveRoom (u8 bank, DrlgRoom*) -> ActiveRoom*: tiles, collision, the room
  kAutomapRoomCallback,  // (ActiveRoom*): the client DRLG's automap callback: every tile of the room onto its layer
  kAutomapSaveCheck,     // the automap serializer's checked 32-bit cell count (D2RCore's): a layer of any size saves
  // Kept between games (UI thread): the key handlers the game's key-action table runs for Tab and the two Show
  // Items keys, and the tail that hands a key binding to that table.
  kShowItemsPress,       // (which: 0 Show Items, 1 Show Items (Unfiltered)): Toggle mode flips it, Hold/Timed turn it on
  kShowItemsRelease,     // (which): Hold mode turns it off; names the two display-mode settings and the on/off bytes
  kAutomapKey,           // () : the Automap key: toggles the automap panel, then asks the panel's UI var
  kKeyActionSelect,      // `lea rdx, [table]` then the press or release dispatch: names the key-action table
  // No durability loss (server thread): the two routines that take durability from a player's gear.
  kItemWear,             // (game, owner, item): a hit's wear roll on one item, the weapon of a player whose melee hit
                         // lands or one armor piece of a player hit; 1 durability, broken (armor) at 0
  kImpaleWear,           // (game, player, weapon, chance, amount): Impale's wear on the weapon it was used with
  // Item level: the server's item writer puts a level in every item it sends a client, the real one only when the
  // item's Items row has ShowLevel (a placeholder 1 otherwise); the client's item-name builder adds it after the name.
  kItemLevelSend,        // the writer's `jne` to its real-level branch after the ShowLevel test (network form only)
  kItemNameBuild,        // (item, char name[0x400]): the inventory's item name (inv.cpp), " (N)" for ShowLevel rows
  // Max affixes (server thread): the item generator's affix steps by quality. Each fills the item's three prefix and
  // three suffix slots through one affix picker and writes them with two slot setters (derived below).
  kMagicAffixes,         // (Unit** item, request) -> 1: a prefix on a coin, a suffix on a coin (sure without a prefix)
  kRareAffixes,          // (item, request) -> 1 when it made any: the rare names, then a rolled count of affixes, at
                         // most 3 a side (expansion items; classic ones have their own step)
  kCraftedAffixes,       // (item, request) -> 1: the rare names, then 1..4 affixes by item level
  // Perfect rolls: a class item's "+skill" lines (0..3 of them, each +1..+3), rolled in a step of their own.
  kClassSkillBonus,      // (game, item, item level, first skill, skill count, bonus): the bonus adds to both rolls
  // ... and a superior item's kind (its QualityItems row), which the superior step picks: a roll on the item's own
  // seed, then the game's test whether the kind it came to goes on the item; the first that does is the item's.
  kSuperiorStep,         // (item, request) -> 1 when the item got a kind (read, not hooked): how many kinds it
                         // picks among, and that it asks the test below
  kSuperiorFits,         // (item, QualityItems row) -> nonzero when the kind goes on the item; its one caller is
                         // the step
  // Best affixes (server thread): the affix picker the magic and crafted steps call (hooked), the game's test that
  // an affix row can go on an item, and the affix table of a data-table bank.
  kAffixPicker,          // (item, spawnable only, must pick, apply its properties, prefix, forced id) -> affix id or 0:
                         // an expansion item goes to D2RCore's picker, a classic one to D2RCore's classic picker
  kAutoAffixPicker,      // ... its twin with a seventh argument, an AutoMagic group, handed on to D2RCore's picker:
                         // the automatic affix, a base's own (a paladin shield's all res), the generator's last pick
  kAffixFitsItem,       // (item, affix row) -> nonzero when the row's item types take the item (and a socket affix
                         // only a base that can have sockets)
  kAffixTable,           // (u8 bank) -> the affix table: +0x00 rows, +0x08 count, +0x18 / +0x20 / +0x28 where the
                         // suffixes, prefixes and automagic rows start (0x8C bytes a row; an id is the index plus one)
  // Cannot be cursed (server thread): the two steps that put a monster's curse on one unit. The curse itself is put
  // on by a routine D2RCore replaced at its entry (it can be called, not hooked); these are its callers.
  kCurseSkillStep,       // (target, context) -> 1 when cursed: a curse skill's step for one unit in its range (the
                         // necromancer's curses, Defense Curse, Blood Mana, the Oblivion Knights' random curse)
  kCursedModStep,        // (game, monster, target, level): the "Cursed" monster modifier's Amplify Damage, for one
                         // unit near the monster
  // Infinite gold (server thread): what every vendor takes its price with.
  kVendorPay,            // (game, player, amount) -> 1 when paid: gold from the inventory, the rest from the stash
  // The home town (server thread, but for the last): the portals a scroll or tome makes, their use, the game's
  // own way from one act to another, a death's wake, and the client's trip through a portal ahead of the server.
  kTownPortalStart,      // (game, player, item) -> al: a town portal's cast: the portal beside the player and the one
                         // in town made, the first kept with the player until the cast is over
  kPortalTownEnd,        // (game, player, portal, destination level, source level) -> the portal made at the
                         // destination, the two linked (any act that is loaded)
  kPortalOperate,        // (context) -> 1 when used: a portal's use (the object operate function of both town
                         // portal classes): the player moved to the other portal, in the same act
  kWarpToLevel,          // (game, player, level, spot): the player moved to a level, into its act first when it is
                         // in another (waypoints, the Hellgate, the travel the act's people offer)
  kLoadAct,              // (game, u8 act): an act made for the game, its town first (the act change's own call)
  kWaypointActive,       // (waypoint data, u16 number) -> nonzero when the character has that waypoint
  kWakeInTown,           // (game, player, packet, size) -> 0: the server's handler of the request a dead player's
                         // client sends: life, mana and stamina filled, the player moved to the town of the act it
                         // died in, then out of its dead mode
  kClientPortalTrip,     // client, UI thread: (player, portal) -> al: whether the client makes the trip through a
                         // town portal itself, ahead of the server (it builds the rooms at the portal's other end
                         // in the act it is in and moves its player there, then asks the server)
  // NPC item services without their quests (Charsi's imbue, Larzuk's sockets, Anya's personalize). The server's
  // handler of the request reads the NPC's record of the game's NPC table and asks the quest the record names for
  // a reward to be had; the client puts a service in an NPC's menu by a table of its own, walked as the menu opens.
  kNpcRecord,            // (u8 bank, NPC class) -> the NPC's record: names the NPC table (read, never called)
  kNpcItemService,       // (game, player, packet, second pass) -> int: the server's handler of an NPC's item
                         // service (read, not hooked): how it reads the record, and what each service does
  kNpcMenuOpen,          // client, UI thread: (NPC, after its speech): an NPC's menu opened: the entries its
                         // quests add, each by the routine its row of the client's table names, then the menu
  // Infinite cube ingredients (server thread). A transmute's second pass hands the recipe it matched to the product
  // routine, which takes every item out of the cube, makes the products, frees what Clear Sockets takes out of the
  // item it changes and every ingredient it used up, and puts the products in the cube. The quest reward giver puts
  // an item in a player's inventory, or at the player's feet, with the game's own routines (derived below). Three of
  // the game's calls are hooked, not the routines they call: other plugins hook those entries (RuffnecKk's Remote
  // Stash the item free, yinyin's Cube Output Quantity the product routine), and the loader takes one hook a routine.
  kCubeProducts,         // (game, player, recipe, its ingredients as matched): a recipe's products made (called)
  kCubeTransmuteCall,    // the transmute handler's call of the product routine (hooked: the call)
  kItemFree,             // (game, item): an item that lies on no inventory and not on the ground freed, with what
                         // is in its sockets (called; the product routine's call of it hooked)
  kSocketedFree,         // (game, item): what is in an item's sockets freed (called; Clear Sockets' call hooked)
  kItemGive,             // (game, player, item code, level, quality, at the feet if no room) -> the item: a quest
                         // reward made and handed over (read, not called): its calls name the routines
  // God mode (any thread): whether a stat of a kind of unit may go down, asked by D2RCore's four stat writers (set
  // and add, of a unit and of a stat list) before they lower a value. It reads the game's no-damage switches.
  kProtectedStat,        // (stat, unit type) -> al: nonzero when the value may not go down
  // The Chronicle (read, never called or hooked): the uniques, set items and runewords a player has found, kept in
  // its player data; the routines say where, how its maps keep their entries, and which rows are entries at all.
  kChronicleOfPlayer,    // (player) -> its Chronicle: the player data plus an offset
  kChronicleFind,        // (Chronicle, u8 kind: 0 set item, 1 unique, 2 runeword, u32 id) -> the entry or 0: where the
                         // kinds' maps are, and a map's layout
  kChronicleShare,       // (Chronicle, u8 kind) -> float: the share of the kind's entries found; names the game's
                         // own lists of the entries there are, and the counts it divides by
  // Identify on pickup (server thread). The pick-up routine moves an item from the ground into the player's
  // inventory, belt or cube, or onto the cursor, and then tells the clients with the item notice; the identify
  // routine is the one an Identify scroll and Deckard Cain call.
  kItemNotice,           // (game, player, item, flags, command, mode, page, body location, x | y << 16): the clients
                         // told where an item went (124 callers; called: the pick-up routine's call of it hooked)
  kItemPickup,           // (player, item id, to the inventory, reach, path test, into the cube) -> al: an item picked
                         // up from the ground (read, not hooked): its last call is the notice of the item's new place
  kItemIdentify,         // (game, player, item, u8 the player's own): an item identified, the client told, a unique
                         // or set item recorded in the Chronicle
  // Passive mercenary and minions (server thread). Every monster's AI tick goes through one dispatcher, and every way
  // an AI finds a target asks one enemy test, but for a target kept on the monster, read through one getter.
  kAiDispatch,           // (game, monster, 0, 0, 0): a monster's AI tick: a target found first for the AIs that take
                         // one handed in, then the AI's own routine (hooked)
  kEnemyTest,            // (game, unit, other, u8 flag in r9b) -> nonzero when the other unit is an enemy of the unit
                         // or of its owner (hooked)
  kEnemyTestEntries,     // its two entry stubs, `mov r9b, 1` and `xor r9d, r9d` each before a jump to it: its only
                         // callers, the first the one 39 calls go to (read, not hooked)
  kAiEnemyCheck,         // (game, unit, other) -> nonzero for an enemy: the AI's own check, the unit searches'
                         // filter; it and the one right after it end in a jump to the first stub (read)
  kKeptTarget,           // (monster) -> the kind of the target kept on it (1 a player, 2 a monster, 3 a unit near, 4
                         // a missile; 0 none): the Warlock's demons keep theirs there (Attract and Confuse set one
                         // on hostile monsters); hooked
  // Permanent revives (server thread). Revive gives the monster it raises the killself monster mod and a game event
  // at the end of its time; the event runs the mod's timer, which takes a player's pet out of its owner's pet list and
  // kills it. The game's lookup of which pet list a unit is in tells a revive from the other pets the timer ends.
  kKillSelfTimer,        // (game, monster, mod, the monster's unique flag): the killself mod's timer: a monster with the
                         // uninterruptable state has the event again 3 frames on, else a player's pet is taken out of
                         // its owner's pet list and killed, any other monster put in its death mode (hooked)
  kPetTypeOf,            // (player, unit id) -> the pet type of the player's pet list the unit is in, 0 none: the first
                         // question of the pet removal the timer calls (called, read only)
  // Named enemies on the map (client, the thread that draws the automap). The automap's pass over the units of the rooms
  // near the player's draws each through one routine: the game's marker decision says which marker and which name,
  // then the unit's place goes through the automap's transform and the marker and the name are drawn.
  kAutomapUnitDraw,      // (unit, the automap's view): one unit's marker and name on the automap. Read only (other
                         // plugins hook it: MapSense, Pyre's loot filter): its calls name the marker decision (hooked,
                         // below), the transform, the marker and name draws and the client's unit name
  kCollisionFlags,       // (room, x, y, mask) -> u16: a subtile's collision flags in the room's map. Read only: where
                         // a built room keeps its collision map, and the map's layout (area names at exits)
  kWarpTilePreset,       // (bank, DRLG room, tile x, y, tile flags, orientation): a warp tile's preset unit, of type 5
                         // and the warp's id for its class. Read only (area names at exits)
  kRoomFillPass,         // (game): once a server frame, every room of each act built since and not filled yet is filled
                         // (its presets, random monsters, object groups, terror). Read only: that a room the
                         // landmarks build ahead is filled by the game itself (roomfill.cpp)
  // Ignore item requirements (any thread). Every test of the game's whether a unit can use an item goes through one
  // routine, on both sides: the client's (wearing, tooltips, the red background) and the server's (an item put on, a
  // worn item's stats counted, a charm's), and D2RCore's tooltip, charm and slot checks call it too.
  kItemRequirements,     // (item, unit, equipping, int* strength met, int* dexterity met, int* level met, body
                         // location) -> nonzero when the unit can use the item: level, strength and dexterity, then
                         // identified, a tome's quantity, 3.3's restricted sockets and the item type's class (hooked)
  kClientMercUsable,     // client, UI thread: (item, any panel) -> al: whether the client's mercenary can wear the item.
                         // Read only: its pet lookup names the client's pet list and the mercenary's pet type
  kPetOfType,            // (game, player, pet type, any) -> the player's live pet of that type: the server's lookup of a
                         // player's mercenary, the one its handlers of the mercenary's gear ask (called)
  // Experience at a kill's full worth (server thread). The kill experience routine asks one routine per receiver (the
  // killer or its party, and the mercenary) what the kill gives it: the monster's experience less the game's penalty
  // for the levels between the receiver and the monster, times the high-level ratio of experience.txt, plus the item
  // bonus, and for a hireling at most a share of its level.
  kKillExperience,       // (game, receiver, its level, the monster's level, the monster's experience on the stack) ->
                         // what the kill gives the receiver (hooked)
  kExpRatio,             // (u8 bank, level) -> the level's ExpRatio (level 0: the shift it is divided by); called only
                         // by the routine above (hooked)
  // Named enemies on the map: the client names a monster in the handler its naming mods run (read, never called).
  kMonsterNaming,        // (unit, mod, unique) : a Herald's, a super unique's, a champion's or a random unique's name,
                         // as string ids into the client's monster data
  // Remove enemy immunities (server thread). A hit's resistance step, once per damage type, reads the defender's
  // resistance and hands it to one routine before the attacker's pierce, the cap and the damage taken off.
  kResistComponent,      // (context, damage type, u8 the damage left at its end) -> the damage after resistance: the
                         // game's own (D2RCore's wrapper calls it first). Read only: its first call is the one below
  kResistAdjust,         // (context, damage type, the defender's resistance) -> the resistance the hit goes by, the
                         // pierce and the cap then taken from it; called only by the routine above (hooked)
  // Remove enemy affixes (server thread). Every mod a monster gets goes through one routine (34 callers in the exe and
  // D2RCore's Herald code); a minion copies its boss's mods instead and runs their makers.
  kMonsterModAdd,        // (game, monster, mod, u8 counted as unique): the mod into the first free of the monster's 9,
                         // then its maker (hooked)
  kMonsterModTest,       // (monster, MonUMod row, u8 expansion) -> nonzero when the monster may take the mod: what the
                         // rollers ask of every candidate (D2RCore's, the game's own, a terror zone's extra mod; hooked)
  kMonsterModsRun,       // (monster): each of the monster's mods' makers run, by every maker that writes the 9 mods
                         // itself (packs, super uniques, champions, D2RCore's Heralds; hooked)
  kClientModLoop,        // client, UI thread: (monster): the client's handlers of a monster's base mods and of its own
                         // (naming, light, the resistance affixes), nothing for an empty list; run at the end of the
                         // client's monster init, at its class change and at packet 0x57, after its resistances are
                         // set (hooked: no enemy immunities on the hover)
  // The panel where DXGI's Present is out of its reach. The game hands every frame to DXGI through one routine of its
  // renderer, on the thread that presents.
  kGamePresent,          // pm_dxgi::Instance::Present (instance, result out, record): the record's +0 the swap chain,
                         // +0x50 the sync interval; IDXGISwapChain::Present by its table (slot 8). Callers: the DX12
                         // renderer's pm_dx12::CmdQueue::Present and the DX11 renderer's two (hooked: the panel drawn
                         // there when another hook took Present's entry and left the panel's out)
  // Chests, uniques, sets and runes on the map (maploot.cpp): the automap draws its cells and its unit crosses through
  // the game's sprite draw; read, never hooked.
  kAutomapListDraw,      // (tileset, list, view, opacities): each cell of one of a layer's lists drawn where it goes
                         // (its tile sprite from the tileset's chunks), through the sprite draw. Read only
  kAutomapMarkerInit,    // (): the automap's tilesets set up and its unit crosses' sprite loaded ("AUTOMAP/Units")
                         // through the game's sprite loader. Read only: the loader and the crosses' sprite
  // Enemies, chests and items on the map: the automap's draw of one unit asks this first, for every unit of the rooms
  // near the player, with the view in rdi and the unit in rbp (callee-saved) all the while. Its one caller.
  kAutomapMarkerDecision,  // (unit, int* marker, int* name kind) -> whether the game draws a marker for the unit, and
                           // which marker and which name (hooked: the unit draw itself is left to other plugins)
  // Auto potions (server thread, but for the sound). A belt key or a right click on a potion has the client send its
  // use request; the server's handler of it does every check and all that follows. The belt's slots are asked through
  // one getter by the client's request builder and by the server's check of the request alike.
  kUseItemRequest,       // (game, player, request: 36 bytes, u8 a second pass) -> int (4: to be done again later, only
                         // an identify's): the server's handler of the client's use-item request (called)
  kBeltItem,             // (inventory, slot 0..15) -> the item in that belt slot, or 0 (called, read only)
  kPlaySound,            // client, UI thread: (sound, unit or 0, 0, 0, u8 0): a sound played; the client's belt routine
                         // plays a potion's use sound with it (called)
  kItemCalc,             // (u8 bank, unit, item, calc) -> int: an Items row's calc worked out from its bank's calc code
                         // (read only: where a bank's data tables keep that code)
  // The map's marks checked against what the game has (mapmarks.cpp, maploot.cpp, once a second on the server thread):
  // read, never called or hooked.
  kServerUnit,           // (game, type, id) -> the game's unit of that type and id: the game's bucket of that type
                         // (a getter by type), walked (read only: where a game keeps its monsters and its items)
  kMonsterSave,          // (game, monster): the record the server keeps of a monster of a room it lets go (its id,
                         // place, life, kind, mods), put at the head of its room's records in the game's lists by act
                         // (read only: where those records are)
  kCount
};

// Addresses derived from the routines above (data the routines refer to).
enum Derived : int {
  dClientUnitTable = 0,  // the client's unit hash table
  dServerUnitTable,      // the authoritative game's unit hash table
  dServerGetUnit,        // the (id, type) lookup that uses the server table
  dClientGetUnit,        // ... and the client table
  dInvulnerablePlayers,  // byte: players take no damage (the game's own debug switch)
  dInvulnerableMonsters, // byte: monsters take no damage
  dPanelSide,            // int: which side panels are open (0 none, 1 right, 2 left, 3 both)
  dLootFilterManager,    // () -> the loot filter's manager (a singleton getter)
  // The antidote's cure calls, in order.
  dStatListByState,      // (unit, state) -> the unit's first stat list for the state, or 0
  dUnlinkStatList,       // (unit, list): off the unit; the list's end callback turns its state off
  dFreeStatList,         // (u8 dataCtx, list)
  dStateOn,              // (unit, state) -> nonzero when the state is on
  dToggleState,          // (unit, state, on): the state's bit, and the unit queued so the clients hear
  // The key use's own calls: the player's inventory, and the item-type test it asks with the key's type.
  dGetInventory,         // (unit, const char* file, int line) -> the unit's inventory
  dItemTypeTest,         // ITEMS_CheckItemTypeId (item, item type) -> nonzero when the item is of that type
  // The automap callback's: the active automap layer, and the level record that names a level's layer.
  dAutomapLayer,         // a pointer to the active layer (its +0x00 is the layer id), 0 before the automap starts
  dLevelDefRecord,       // (u8 bank, level id) -> the level's record (+0x08: the automap layer its map is kept on)
  // The Show Items release handler's calls: the two display-mode settings, their value, and the on/off setter
  // (which names the on/off bytes).
  dItemNameDisplay,      // () -> the "Item Name Display" setting (the value is 0 hold, 1 toggle, 2 timed)
  dUnfilteredNameDisplay,  // () -> the "Unfiltered Item Name Display" setting
  dSettingValue,         // (setting) -> its value
  dShowItemsState,       // {u8* on, u64 count}: on[0] Show Items, on[1] Show Items (Unfiltered)
  dUiVars,               // the classic UI vars: a byte per panel id, nonzero while the panel is open
  dPanelRules,           // the panel gate's rules: per open panel a row of 32 int32, one per panel that opens
                         // (1: the open one is closed; 2, 3: the new one is refused)
  dKeyActions,           // the key-action table: {press, release, flags}, 0x18 bytes per action id
  // A Worldstone Shard's use and the zone job's rotation: the terror routines (named only when both make the same
  // calls, and the game and config layouts terror.cpp reads are where their code has them).
  dTerrorEnabled,        // (game) -> bool: the game has terror zones
  dTerrorApply,          // (game, zone, u8 kind): the zone's levels terrorized (1 the rotation's, 2 manual); D2RCore's
  dTerrorClientUpdate,   // (game): every client in the game is sent the terrorized levels
  dTerrorRemoveKind,     // (game, u8 kind): one kind of terror taken off, then the levels waiting behind it applied
  // The magic affix step's calls: the affix picker, and the prefix and suffix slot setters (item, id, slot).
  dPickAffix,            // (item, spawnable only, must pick, apply its mods, prefix, forced id) -> affix id or 0
  dSetPrefix,
  dSetSuffix,
  // The rare step's: its two picks call D2RCore's picker straight (the call instructions, suffix then prefix), and
  // after its loop each slot's affix is applied with the game's apply routine.
  dRarePickSuffix,
  dRarePickPrefix,
  dApplyAffix,           // (0, 0, item, affix row, 0, 0): the row's properties onto the item, rolled as the picker does
  // The curse steps' call: what puts a state with its stats on a unit for a time (D2RCore's at its entry).
  dCurseApply,
  // The town portal's: the pair maker its cast calls (which calls the town end maker), and the setter of an
  // object's destination the town end maker calls (D2RCore's).
  dPortalPair,
  dSetObjectDest,        // (object, u16 level)
  // The item expiry's: the room unlink its call names (its two calls before it the removal notice and the collision
  // footprint found above), the entry the game's own callers call, whatever is there now.
  dRoomUnlink,           // (unit)
  // Spending points (kSpendStatPoint, kSpendSkillPoint).
  dItemsRefresh,         // (game, player, 0, 0): what the player's items give, worked out again (the reset's call)
  dUnitSkill,            // (unit, skill, owner -1) -> the unit's own skill of that id, or 0 (the skill point's call)
  dSkillLevel,           // (unit, its skill, 0, 0) -> the skill's level without bonuses: the points in it (the same)
  dCount
};

struct Spec {
  Id id;
  const char* name;
  const char* pattern;  // IDA/CE style, ?? = wildcard
  int offset;           // the pattern starts this many bytes into the routine
  uint64_t seed_rva;    // where the 92777 research found it (0 = unknown)
};

struct Result {
  uint64_t rva = 0;  // the routine's RVA: the first match minus Spec::offset (0 = none)
  int hits = 0;      // how many matches the image has (1 is what a usable site needs)
  uint64_t all[4] = {};  // up to four match RVAs, for the sites that legitimately have two
  uintptr_t taken_to = 0;  // another plugin's hook on the routine: where the jump over its entry leads (0: none)
};

const Spec& spec(Id id);
const Result& result(Id id);
// A routine another plugin has hooked (the loader's hooks write a 5-byte jump over its entry and leave the rest as it
// was) is found by its signature less those bytes: the routine can be read and called (a call goes through that
// hook, as the game's own do), never hooked by this plugin. Where the hook's jump leads ("pyre-lootfilter.dll+0x1A2B"),
// or null when the entry is the game's own code.
const char* taken_by(Id id);
int taken_count();  // how many of the routines found have their entry taken by another plugin's hook
inline bool found(Id id) { return result(id).hits == 1; }
uintptr_t address(Id id);      // exe base + rva, or 0 when not found exactly once
uintptr_t derived(Derived d);  // 0 when not derived
int unit_next_offset();        // the unit field that links a hash bucket's units (0 when not derived)
int unique_bits_offset();      // the game's "unique dropped this game" bits (a dword per 32 rows; 0 when not derived)
int key_item_type();           // the item type the key use looks for (ItemTypes row; 0 when not derived)
int automap_panel_id();        // the UI var the Automap key asks about after its toggle (0 when not derived)
// What the affix steps are made of, read from their own code and data (a zero: not derived).
struct AffixFacts {
  int prefix_slots = 0;  // where the item data keeps its three prefix ids (the prefix setter's store; before +0x00)
  int suffix_slots = 0;  // ... and its three suffix ids, right after them
  int jewel_type = 0;    // the item type the rare step counts as a jewel
  int rare_max = 0;      // the rare step's highest count (the top of its table)
  int jewel_max = 0;     // ... and a jewel's (a base plus a coin)
  int crafted_max = 0;   // the crafted step's highest count (its top item-level minimum, the top of its roll)
  int skill_bonus = 0;   // a class skill step bonus that puts its count roll and every level roll at their tops
  bool auto_same = false;  // the automatic affix's picker calls the affix picker's two pickers, with its group
};
const AffixFacts& affix_facts();
// How the superior step picks a kind, read from its own code (not known: nothing is taken for granted).
struct SuperiorFacts {
  bool known = false;       // the step counts its kinds and asks the hooked test the way it was read
  int few = 0;              // the kinds a base that is thrown or has no durability picks among, from the first on
  int no_durability_at = 0;  // where an Items row says the base has no durability (a byte)
  int thrown_at = 0;        // where an ItemTypes row says the type is thrown (a byte)
};
const SuperiorFacts& superior_facts();
// What the curse steps and the town portal are made of, read from their own code (a zero: not derived).
struct CurseFacts {
  int state_offset = 0;      // where a curse skill's step keeps the state it puts on, in its context
  int amplify_skill = 0;     // the skill the Cursed monster modifier casts (Amplify Damage)
  int skill_state = 0;       // where a Skills row has the state the skill puts on its targets
};
const CurseFacts& curse_facts();
struct PortalFacts {
  int portal_class = 0;      // the object class of the portal a town portal's cast makes
  int town_spot = 0;         // the kind of spot in a town where its portals stand
  int used_state = 0;        // the state a player has for a moment after a portal's use
  int class_offset = 0;      // where a portal's use finds the object's class in its context
  int acts_offset = 0;       // where the game record keeps its acts ({acts, count})
  int other_level_offset = 0;  // where a client's portal keeps the level its other end stands in (a u16 of the unit)
};
const PortalFacts& portal_facts();
// A death's wake, read from its handler's code.
struct WakeFacts {
  bool known = false;        // the handler asks for the dead mode and moves the player with the move to a level
  int dead_mode = 0;         // the mode a player must be in to be woken
  int town_spot = 0;         // the kind of spot in the town where it wakes (0: where a game starts, too)
};
const WakeFacts& wake_facts();
// The NPC item services, read from the code of the three routines above (not known: nothing is taken for granted).
struct NpcFacts {
  bool known = false;        // all of it was found, and the server's and the client's side fit together
  uintptr_t records = 0;     // the NPC table: a record per NPC, the NPC's class (int16) first
  int record_size = 0;
  int record_count = 0;
  int service_at = 0;        // where a record has the item service its NPC does (0 none)
  int quest_at = 0;          // ... and the quest that asks for it, plus one (0: no quest asks)
  int quest_max = 0;         // the highest the handler takes there
  int pending_flag = 0;      // the quest flag the handler asks for: a reward to be had
  int imbue = 0;             // the services' numbers, each told by what the handler does for it: an item made
  int sockets = 0;           // again as a rare one, the socketed flag set, the personalized flag set
  int personalize = 0;
  uintptr_t menu_rows = 0;   // the client's rows: {int32 NPC class, int32 quest, int32 flag, int32 value, routine}
  uintptr_t menu_count = 0;  // where their count is (an int32)
  int menu_row_size = 0;
};
const NpcFacts& npc_facts();
// Infinite cube ingredients, read from the code of the routines above (not known: nothing is taken for granted).
// The three calls are `call rel32` instructions (five bytes), each checked to call the routine it is named for.
struct CubeFacts {
  bool known = false;             // all of it was found, and the routines the four call in common are the same ones
  uintptr_t products_call = 0;    // the transmute's call of the product routine
  uintptr_t ingredient_call = 0;  // the product routine's call of the item free for an ingredient it used up
  uintptr_t sockets_call = 0;     // ... and its call of the socket contents' free for Clear Sockets (0: not found)
  // How the quest reward giver puts an item in the inventory:
  uintptr_t page_grid = 0;        // (player, page, not classic) -> the grid of an inventory page
  uintptr_t grid_spot = 0;        // (inventory, item, grid, u16* x, u16* y, page) -> nonzero with a free spot there
  uintptr_t inventory_move = 0;   // (player, places, unit ids, count, 0) -> al: the items put where the places say
  uintptr_t item_notice = 0;      // (game, player, item, flags, command, mode, page, body location, x | y << 16):
                                  // the client told of an item (the product routine tells it the same way)
  uintptr_t charm_counts = 0;     // (item, player) -> nonzero when the item's stats count where it lies (a charm)
  uintptr_t refresh_items = 0;    // (game, player, 0, 0): what the player's items give, worked out again
  // ... and at the player's feet (the product routine's own "keep the socket contents" uses the same setters):
  uintptr_t item_flags = 0;       // (item, flags, on)
  uintptr_t item_page = 0;        // (item, page)
  uintptr_t item_body = 0;        // (item, body location)
  uintptr_t unit_mode = 0;        // (unit, mode)
  uintptr_t unit_x = 0;           // (unit, x)
  uintptr_t unit_y = 0;           // (unit, y)
  uintptr_t unit_coords = 0;      // (unit, int32 out[2])
  uintptr_t ground_spot = 0;      // (game, room, int32 at[2], int32 out[2], u8 1) -> the room of a free spot, or 0
  uintptr_t ground_put = 0;       // (game, player, item, room, x, y): the item on the ground there, the clients told
  // How the product routine takes the items out of a socketed item and keeps them:
  uintptr_t first_item = 0;       // (inventory) -> its first item, or 0
  uintptr_t take_out = 0;         // (inventory, item) -> the item, taken out of it (0 when it was not in it)
};
const CubeFacts& cube_facts();
// The Chronicle, read from the code of the three routines above (not known: nothing is taken for granted).
struct ChronicleFacts {
  bool known = false;
  int of_player = 0;             // where a player's data keeps its Chronicle
  int sets_at = 0;               // where the Chronicle keeps its map of set items found (kind 0)
  int uniques_at = 0;            // ... of uniques found (kind 1)
  int count_at = 0;              // a map: how many buckets (a power of two)
  int buckets_at = 0;            // ... the buckets
  int next_at = 0;               // an entry: the next of its bucket
  int key_at = 0;                // ... its id (u32): the row
  uintptr_t unique_list = 0;     // the game's uniques that are entries: {data, count}, a pointer to the row each,
  uintptr_t unique_count = 0;    // the row's id its first 16 bits
  uintptr_t unique_total = 0;    // how many it counts (u64)
  uintptr_t set_list = 0;        // ... the set items and the sets: {row, u64 tag} each, a set item tagged 0
  uintptr_t set_count = 0;
  uintptr_t set_total = 0;       // how many set items it counts
  int set_entry = 0;             // bytes an entry of the set list
};
const ChronicleFacts& chronicle_facts();
// Identify on pickup, read from the code of the three routines above (not known: nothing is taken for granted).
struct IdentifyFacts {
  bool known = false;          // the pick-up routine's notice of the item's new place and the identify routine's
                               // notice both call the notice routine
  uintptr_t pickup_call = 0;   // the pick-up routine's call of the notice of the item's new place (`call rel32`)
  uint32_t identified = 0;     // the item flag the identify routine tests and sets
};
const IdentifyFacts& identify_facts();
// The protected-stat test reads the no-damage switches ExecuteEvents reads (players first, monsters last).
bool protected_stat_checked();
// The enemy test is what the AI asks: its two entry stubs jump to it, and the AI's own two enemy checks end in a jump
// to the first.
bool enemy_test_checked();
// Permanent revives, read from the code of the two routines above (not known: nothing is taken for granted).
struct ReviveFacts {
  bool known = false;         // the killself timer removes a player's pet with its kill flag, through a routine that
                              // asks the pet lookup above first
  uintptr_t pet_removal = 0;  // (game, owner, unit id, kill): the pet out of its owner's pet list, killed
};
const ReviveFacts& revive_facts();
// Named enemies and landmarks on the map, read from the code of the automap's routines (not known: nothing is taken for
// granted). The automap callback's reveal of a whole room puts each of its floor tiles on with the per-tile add (the
// tile lookup table says which cell a tile is), and in a tail jump each unit of the room whose icon shows with the unit
// cell add; both put a cell on one of the active layer's lists with the list insert. CreateActiveRoom makes a DRLG room's
// preset units; the automap's draw of one unit has the transform and the marker and name draws.
struct MapFacts {
  // Landmarks: the waypoint tiles and the preset objects' icons.
  bool tiles = false;          // the per-tile add, the lookup table and the tile and record layouts are as read
  bool objects = false;        // the list insert, the Objects row's icon and the reveal's three rules are as read
  bool presets = false;        // a DRLG room's preset units are kept where CreateActiveRoom's preset step puts them
  bool room_presets = false;   // ... and a built room's are moved into its own list (room-relative places)
  int room_presets_at = 0;     // a DRLG room: its own preset units' list (+0x10 the next; x and y less its own subtiles)
  uintptr_t tile_add = 0;      // (u8 bank, tile, DRLG room, list): a tile put on a layer's list, as its reveal does
  uintptr_t list_insert = 0;   // (list, {node, bool} out, key): a cell put on one of a layer's lists (no twin)
  int floor_list = 0;          // where a layer keeps its floor tiles' list
  int object_list = 0;         // ... and its units' icons (objects, a few monsters)
  uintptr_t lookup_records = 0;  // the tile lookup's records: {data, count}, 0x20 bytes a record
  uintptr_t lookup_index = 0;  // ... and by level type the records it walks: {int32 first, int32 last}
  int tile_type_at = 0;        // a tile's graphics record: its type (a floor, a wall ...), style and sequence
  int tile_style_at = 0;
  int tile_sequence_at = 0;
  int level_type_at = 0;       // a level's record: its level type (what the lookup is asked for)
  int object_cell_at = 0;      // an Objects row: the cell of its icon (0: none)
  int stash_class = 0;         // the stash's object class: its icon only in two acts (from the first of them)
  int stash_act = 0;
  int stash_acts = 0;
  int stairs_class = 0;        // the sewer stairs': only once open (that mode)
  int stairs_mode = 0;
  int arcane_class = 0;        // the Arcane Sanctuary's waypoint object: only in that level
  int arcane_level = 0;
  // Named enemies: the automap's draw of one unit.
  bool draw = false;           // the routine's calls and the view's fields are as read
  uintptr_t to_map = 0;        // (view, uint64 out, x | y << 32 pixels) -> out: the point on the automap's screen
  uintptr_t draw_marker = 0;   // (x | y << 32, marker 0 .. 7, float scale): one of the automap's unit markers
  uintptr_t draw_name = 0;     // (UTF-8 text, x | y << 32, float scale, color): a name above that point
  uintptr_t unit_name = 0;     // (unit) -> UTF-8: the client's name of a unit (a unique monster's own name)
  int name_color = 0;          // the color the game draws an NPC's name in on the automap
  bool decision = false;          // the unit draw asks the marker decision found first, with the view in rdi and the
                                  // unit in rbp (`mov rdi, rdx`, `mov rbp, rcx` before the call)
  uintptr_t decision_return = 0;  // where that call returns to in the unit draw: the decision's only caller
  // Area names at exits: how a built room is linked to the rooms of the areas next to it.
  bool exits = false;          // the near rooms, the warp links, the warp tiles' presets and the collision map as read
  int near_at = 0;             // a DRLG room: its near rooms {DRLG room* array, u64 count} (other areas' among them)
  int links_at = 0;            // ... its warp links: {+0 the DRLG room at the other end, +8 the next, +0x20 the warp}
  int warp_id_at = 0;          // a warp's record (LvlWarp): its id, the class of its tile's preset unit
  int warp_preset_type = 0;    // the preset unit type of a warp tile
  int collision_at = 0;        // an ActiveRoom: its collision map {x, y, width, height (subtiles), ... +0x20 u16 flags}
};
const MapFacts& map_facts();
// Rooms filled ahead (roomfill.cpp): a server room built is put on its act's list of rooms, and the game's fill pass
// fills every one of them not filled yet; what that leaves in a room is read from its units.
struct FillFacts {
  bool known = false;          // the fill pass's steps, the room's state and the unit walk are as read
  int room_state_at = 0;       // an ActiveRoom: its state, whose filled bit the pass tests and sets
  uint32_t filled_bit = 0;
  uint32_t monsters_bit = 0;   // ... and its monsters' bit, which the pass sets in both of its branches: a room filled
                               // before (the server let it go and it was built again) has only its units made again
                               // (0x503790: its saved ones), and has the filled bit from the start (0 not known)
  int room_units_at = 0;       // ... its first unit (the pick-up's walk: 0x2EFD90)
  int unit_next_at = 0;        // a unit: the next of its room (0x34B4A0)
};
const FillFacts& fill_facts();
// Icons on the map (maploot.cpp): the game's sprite routines, the automap's crosses and its tiles, read from the
// automap's marker draw, its list draw and the routine that loads its crosses (not known: nothing is taken for
// granted). A sprite object is 0x10 bytes {HD sprite, legacy sprite}; the draw's options are a block of 0xA4 bytes:
// +0x00 a tint (four floats, {1, 1, 1, 0} none), +0x10 the opacity (a float), +0x18 the frame, the rest 0.
struct SpriteFacts {
  bool known = false;            // all of the below is as read
  uintptr_t draw = 0;            // (sprite object, int32 place[2], options, float scale): the game's sprite draw
  uintptr_t load = 0;            // (sprite object, const char* name, u8 0): the game's sprite loader (a name under
                                 // data/hd/global/ui/, ".sprite" after it)
  uintptr_t crosses = 0;         // the automap's unit crosses' sprite object (8 frames)
  uintptr_t cross_size = 0;      // ... a frame's width and height (two int32), centred on the point they mark
  int crosses_count = 0;         // the frames the marker draw takes
  int hd_frames_at = 0;          // an HD sprite: its frame count (the frame count getter's read)
  int hd_width_at = 0;           // ... a frame's width and height (the frame size getter's reads)
  int hd_height_at = 0;
  // The automap's tiles, tileset 0 (the one the layers' icons are drawn from).
  uintptr_t tile_chunks = 0;     // {sprite objects (0x10 bytes each), u64 count}
  uintptr_t tile_per_chunk = 0;  // int32: the tiles of a chunk
  uintptr_t tile_total = 0;      // int32: all of the tileset's tiles
  int32_t tile_dy = 0;           // tileset 0's y offset (its record in the table the list draw reads)
  int cell_left = 0;             // the list draw: a cell's x less this, its y plus cell_down, before the scale
  int cell_down = 0;
};
const SpriteFacts& sprite_facts();
// Ignore item requirements (requirements.cpp), read from the requirement test's own code and the routines it calls (not
// known: nothing is taken for granted). Past level, strength and dexterity the test asks, in this order: the item's
// identified flag; a tome's quantity; the restricted-socket test, at the item type's two body locations (both must
// refuse) or at the one it was asked about; the item type's class, the only class that can use it when below
// class_none: a player's own, or for a monster that is a hireling (its Hireling row's kind not 0) the class its row
// lets it use when it carries the mercenary flag (none otherwise). The rows are read where the game's getters read
// them: a bank's data tables, a pointer each in an array.
struct RequirementFacts {
  bool known = false;            // all of the above is as read
  uintptr_t restricted = 0;      // (unit, item, body location) -> al: another item the unit wears shares a restricted
                                 // socket type with this one (3.3's Colossal Jewels); called the way the test calls it
  uint32_t identified = 0;       // the item flag (item data +0x18) it asks for
  int tome_type = 0;             // an item of exactly this type needs a quantity of at least 1 ...
  int quantity_stat = 0;         // ... in this stat
  uintptr_t tables = 0;          // the data tables of a bank: a pointer per bank, 16 bytes apart (banks 0 .. 3)
  int items_at = 0;              // Items rows in a bank's tables: {rows, u64 count}
  int item_row = 0;              // ... bytes a row
  int item_type_at = 0;          // ... a row's item type (int16)
  int types_at = 0;              // ItemTypes rows: {rows, u64 count}
  int type_row = 0;
  int body1_at = 0;              // ... a row's two body locations (bytes)
  int body2_at = 0;
  int class_at = 0;              // ... its class (a byte)
  int class_none = 0;            // a class at or above it is none: any class can use the type
  int hirelings_at = 0;          // Hireling rows: {rows, u64 count}
  int hireling_row = 0;
  int hireling_version = 0;      // ... the version (u16 at +0) of an expansion bank's rows (a classic bank's are 0)
  int hireling_monster_at = 0;   // ... a row's monster class (int32)
  int hireling_kind_at = 0;      // ... what the class test asks first (int32; 0: the monster is no hireling)
  int hireling_class_at = 0;     // ... the class whose class-only items the hireling may use (int8; below 0 none)
  uint32_t mercenary_flag = 0;   // the unit flag (+0x124) the hireling's class asks for
  // The mercenary's client copy: the client's own pet list names it (the client's check of what the mercenary can
  // wear looks it up there by its pet type and the local player as its owner).
  uintptr_t client_pets = 0;     // the list's head (a pointer to its first node)
  int pet_type_at = 0;           // a node: its pet type, its unit's id, its owner's id, nonzero when it is gone (the
  int pet_id_at = 0;             // lookup the client asks skips such a node), the next node
  int pet_owner_at = 0;
  int pet_gone_at = 0;
  int pet_next_at = 0;
  int mercenary_pet = 0;         // the mercenary's pet type
  // The items worked out again: the cube's refresh (cube_facts().refresh_items), checked to ask the requirement test.
  uintptr_t refresh = 0;         // (game, unit, 0, 0); 0 when it does not
};
const RequirementFacts& requirement_facts();
// Experience at a kill's full worth, read from the kill's experience routine (not known: nothing is taken for granted).
// A hit's resistance step hands the defender's resistance to the hooked routine first, its answer to the pierce.
bool resist_adjust_checked();
// Where a monster keeps its 9 mods, from the getter the routine that runs their makers asks first (0: not derived).
int monster_mods_at();  // in the monster's data (unit +0x10)
uintptr_t monster_mod_makers();  // the server's maker table, a pointer a mod (0: not derived)
uintptr_t client_mod_handlers();  // the client's handler table of the mods, a pointer a mod (0: not derived)
bool kill_experience_checked();  // it asks the level penalty with its third and fourth arguments (the receiver's level,
                                 // then the monster's), the penalty gives two equal levels the whole amount, and both
                                 // of its calls of the ratio getter are the hooked one
// The client's names of monsters, read from its naming handler and the routines it calls (not known: nothing is taken
// for granted). A server unit carries what the client is sent: the name seed, the kind, the mods, the super unique row.
struct NameFacts {
  bool known = false;
  int seed_at = 0;               // monster data: the name seed (u16) a random unique is named by
  int mods_at = 0;               // ... its mods (9 bytes; a 0 ends them)
  int super_at = 0;              // ... its super unique row (u16)
  int herald_stat = 0;           // a Herald: the string of the key below and this stat's value ...
  char herald_key[16] = {};      // ... ("HeraldName" N)
  char herald_default[16] = {};  // ... or of this key when there is none
  uint16_t super_default = 0;    // a super unique whose row names no string: this one
  uint16_t champion_format = 0;  // a champion: this format, with its type's string (by its mod) and its monster's name
  int champion_types = 0;        // the types: each mod compared but the last, whose string is taken when none is
  int champion_mod[8] = {};
  uint16_t champion_text[8] = {};
  int fixed_mod = 0;             // the naming mod that gives one fixed string (Blood Raven's): no random name for it
  int base_mod = 0;              // the first of the base mods the client runs before a monster's own (a naming one)
  uint16_t unique_format1 = 0;   // a random unique: a prefix and a suffix ...
  uint16_t unique_format2 = 0;   // ... and an appellation, on a coin
  uint32_t coin_mod = 0;         // the coin: a step of the name's stream, lo % coin_mod below coin_below
  uint32_t coin_below = 0;
  uint32_t seed_hi = 0;          // the name's stream: lo the seed, hi this
  uintptr_t tables = 0;          // the data tables of a bank: a pointer per bank, 16 bytes apart (banks 0 .. 3)
  int lists_at = 0;              // a bank's data tables: the name lists {u16* string ids, u64 count}, prefixes first,
  int list_stride = 0;           // then suffixes and appellations this far apart
};
const NameFacts& name_facts();
// Auto potions, read from the code of the routines above and of the regeneration (not known: nothing is taken for
// granted). A potion's amounts are calcs in its Items row: offsets into its bank's calc code, which the evaluator reads
// from the bank's data tables; a running potion's stream ends at a frame of the game's frame counter.
struct PotionFacts {
  bool known = false;      // all of the below was found where expected
  uintptr_t tables = 0;    // the data tables of a bank: a pointer per bank, 16 bytes apart (the evaluator's getter)
  int calc_code_at = 0;    // a bank's data tables: its calc code {u8* code, u64 size}
  int frame_at = 0;        // the game record: the frame counter (int32) the regeneration and the potions read
};
const PotionFacts& potion_facts();
// What the map's marks are checked against (not known: nothing is taken for granted), read from the code of the two
// routines above. A game keeps its units in lists by type, 128 buckets each (by id & 127), a unit's next in its bucket
// at next_at; and, for each act, the records of the rooms it let go, by their place: each room's monsters (saved with
// their ids, which the room's fill gives them again as it is built again), its objects and its items.
struct ServerUnitFacts {
  bool units = false;          // the lists below were read
  int monsters_at = 0;         // the game: its monsters' 128 buckets
  int items_at = 0;            // ... its items'
  int next_at = 0;             // a unit: the next of its bucket
  bool saved = false;          // the saved monsters below were read
  int records_at = 0;          // the game: {a list of rooms per act, u64 how many acts}
  int records_count_at = 0;    // ... the count, this far from records_at
  int room_next_at = 0;        // a room's records: the next room's
  int room_monsters_at = 0;    // ... its monsters' first record
  int record_id_at = 0;        // a monster's record: the id it had and gets again
  int record_next_at = 0;      // ... the room's next monster record
  int record_flags_at = 0;     // ... its flags (u32), of which
  uint32_t record_dead = 0;    // ... this one says it was saved dead (mode 12 or 0): made again as a corpse
};
const ServerUnitFacts& server_unit_facts();
uintptr_t call_target(Id site);  // where a call-site entry's `call rel32` goes (0 when unknown or not a call)
uintptr_t exe_base();
// The live bytes at a routine's entry (the signature's span), for the loader's expected-bytes checks: 0 when they are
// no longer the signature's (another plugin's hook over the entry), so that no hook goes over another's.
size_t entry_bytes(Id id, uint8_t* out, size_t capacity);
// What changed at a routine's entry since the image was read, for the log of a hook refused for it: another plugin's
// hook put over it since ("a jump to foo.dll+0x1A2B"), else where its bytes first differ from the signature's.
void describe_entry(Id id, char* out, size_t size);
// What the bytes at a call the plugin hooks (or a routine it calls) are now, for the log: a call or a jump and where
// it leads ("a jump to foo.dll+0x1A2B", "a call of 0x43EC10"), else the first five bytes.
void describe_code(uintptr_t at, char* out, size_t size);

// True once the image is decrypted: the probe signature (a routine the loader does not patch) matches.
bool image_ready(uintptr_t exe_base);
// Scan the image's .text once; logs every result. Returns how many sites matched exactly once.
int resolve(uintptr_t exe_base);
// After resolve: the data addresses the routines refer to. Logs each.
void derive();
// Write the image as it is in memory to `path` (fix_dump.py makes it loadable). Returns bytes written.
size_t dump_image(uintptr_t exe_base, const wchar_t* path);

}  // namespace d2rcc::sites
