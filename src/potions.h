#pragma once

#include <D2RLPlugin/api.h>

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace d2rcc::game {
struct Unit;
}

// Auto potions: healing and mana potions drunk as they are needed, a rejuvenation against a lethal hit (as if drunk
// just before it) or below a line, the mercenary fed from your belt. Asked 2026-11-07 ("add a new cheat that
// automatically uses a health potion as needed ... we'll need to do all this again for mana potions"). The game's own
// rules make most of the design (the record: the potion use callbacks, the regeneration):
// - a healing or mana potion (pSpell 3, 0x57ECB0) heals its amount - calc1 shifted into 256ths of a point, times the
//   class's HealthPotionPercent or ManaPotionPercent (CharStats) for a player, twice for anyone else, doubled on a roll
//   of vitality or energy - over its length (its len calc, in frames), through one stat list per potion state
//   (healthpot with hpregen, manapot with manarecovery): a potion drunk while one runs adds its amount to what is left
//   and spreads the sum over what is left plus its own length, so two potions of a kind heal at one potion's rate for
//   twice as long;
// - the regeneration deletes the healing stream the frame life would pass its top (life set to the top), and the mana
//   stream once mana is full: whatever was still to come is lost;
// - a rejuvenation (pSpell 5, 0x57F790) gives its percents of the tops of life and mana at once.
// So a trigger counts what is still to come, the potion drunk is the biggest whose whole amount fits the room left,
// and a rejuvenation is the one way to heal at once. A potion is drunk the way a belt key or a right click drinks it:
// the client's use request, built as its belt routine builds it, handed to the server's own handler of it, which does
// every check and everything that follows (the item taken, the potions above it in the belt moved down, the client
// told). Approved 2026-11-07 (notes/approvals.md).
namespace d2rcc::potions {

using game::Unit;

// --- the rules (pure; tests/test_potions.cpp) ---------------------------------------------------------------------

// A value in the game's calc code (an Items row's calcs are offsets into its bank's): a constant is one push - 7 a
// signed byte, 8 a signed 16-bit value, 9 a 32-bit one (the interpreter 0xA234B0) - followed by the end, a 0. Anything
// else is worked out at run time, and is no constant here.
constexpr int64_t kNotConstant = INT64_MIN;
inline int64_t calc_constant(const uint8_t* code, size_t size, uint32_t at) {
  if (!code || at >= size) return kNotConstant;
  const uint8_t op = code[at];
  const size_t width = op == 7 ? 1 : op == 8 ? 2 : op == 9 ? 4 : 0;
  if (!width || at + 1 + width >= size || code[at + 1 + width] != 0) return kNotConstant;
  const uint8_t* v = code + at + 1;
  if (width == 1) return static_cast<int8_t>(v[0]);
  if (width == 2) return static_cast<int16_t>(static_cast<uint16_t>(v[0] | (v[1] << 8)));
  int32_t d = 0;
  std::memcpy(&d, v, sizeof(d));
  return d;
}

// What a healing or mana potion's stream comes to for the unit that drinks it, in 256ths of a point, the way the game
// works it out (0x57ECB0, its class percent 0x3749A0 / 0x374AD0): the amount shifted into 256ths, a player's class
// percent (rows that cannot be read count 100), anyone else's twice, then the stream stat's own shift (its
// ItemStatCost row's +0x14: 0 for hpregen and manarecovery); then spread over the length as a whole number a frame, so
// the stream is that times the length. The roll that doubles it is left out: it cannot be told ahead.
inline int64_t stream_total(int64_t amount, int64_t frames, int percent, bool player, int shift = 0) {
  if (amount <= 0 || frames <= 0 || shift < 0 || shift > 16) return 0;
  int64_t v = amount << 8;
  v = player ? v * (percent > 0 ? percent : 100) / 100 : v * 2;
  v <<= shift;
  return v / frames * frames;
}

// A rejuvenation's part of a top (life or mana, 256ths): the percent of it, the whole top at 100 (0x57F790).
inline int64_t rejuv_part(int64_t top, int percent) {
  if (top <= 0 || percent <= 0) return 0;
  return percent >= 100 ? top : top * percent / 100;
}

// When a healing or mana potion is wanted. now and top are life (or mana) and its top, to_come what a running potion
// still has to give, all in 256ths. While a potion of the kind runs none is wanted, whatever the trigger: a second one
// is pooled with it and heals no faster, so drinking it only spends it (a trigger it could not reach would otherwise
// drink one a frame until the belt is empty: a report of 2026-11-09, small potions against a high line).
//   kFits:         the room left (top - now) holds the whole of the smallest potion in reach (none of it is lost when
//                  life or mana tops out); value is not used.
//   kBelowPercent: now below value percent of the top.
//   kBelowPoints:  now below value points.
enum class When : int { kFits = 0, kBelowPercent = 1, kBelowPoints = 2 };
constexpr int kWhenCount = 3;
inline int64_t room_left(int64_t now, int64_t top, int64_t to_come) {
  const int64_t room = top - now - (to_come > 0 ? to_come : 0);
  return room > 0 ? room : 0;
}
inline bool wanted(When w, int value, int64_t now, int64_t top, int64_t to_come, int64_t smallest) {
  if (top <= 0 || now >= top || to_come > 0) return false;
  const int64_t sum = now + (to_come > 0 ? to_come : 0);
  switch (w) {
    case When::kFits:
      return smallest > 0 && room_left(now, top, to_come) >= smallest;
    case When::kBelowPercent:
      return value > 0 && sum < top * value / 100;
    case When::kBelowPoints:
      return value > 0 && sum < static_cast<int64_t>(value) << 8;
  }
  return false;
}

// Which of the potions in reach to drink: the biggest whose whole amount fits the room left; when none fits, the
// smallest (the least of it is lost). Among equal amounts the first: the belt in the order its keys reach it, then the
// inventory. -1 when there is none.
inline int choose(const int64_t* amounts, size_t n, int64_t room) {
  int best = -1, smallest = -1;
  for (size_t i = 0; i < n; ++i) {
    const int64_t a = amounts[i];
    if (a <= 0) continue;
    if (a <= room && (best < 0 || a > amounts[best])) best = static_cast<int>(i);
    if (smallest < 0 || a < amounts[smallest]) smallest = static_cast<int>(i);
  }
  return best >= 0 ? best : smallest;
}

// A rejuvenation against a hit that would kill, as if drunk just before it: life afterwards is the life it brings,
// capped at the top, less the hit. The smallest rejuvenation that leaves a point of life (256ths); -1 when none
// does (the hit kills all the same, and none is spent on it).
constexpr int64_t kOneLife = 256;
inline int64_t life_after(int64_t now, int64_t top, int64_t rejuv, int64_t damage) {
  const int64_t healed = now + rejuv < top ? now + rejuv : top;
  return healed - damage;
}
inline int choose_saving(const int64_t* amounts, size_t n, int64_t now, int64_t top, int64_t damage) {
  int pick = -1;
  for (size_t i = 0; i < n; ++i) {
    if (amounts[i] <= 0 || life_after(now, top, amounts[i], damage) < kOneLife) continue;
    if (pick < 0 || amounts[i] < amounts[pick]) pick = static_cast<int>(i);
  }
  return pick;
}
// ... below the rejuvenation line: the smallest that brings life back to the line; when none does, the biggest.
inline int choose_rejuv(const int64_t* amounts, size_t n, int64_t now, int64_t line) {
  int enough = -1, biggest = -1;
  for (size_t i = 0; i < n; ++i) {
    const int64_t a = amounts[i];
    if (a <= 0) continue;
    if (now + a >= line && (enough < 0 || a < amounts[enough])) enough = static_cast<int>(i);
    if (biggest < 0 || a > amounts[biggest]) biggest = static_cast<int>(i);
  }
  return enough >= 0 ? enough : biggest;
}

// The belt: 16 slots, four columns of up to four rows (the slot is row * 4 + column; a key drinks its column's row 0).
// Taking the item at a slot, the items in its column above the lowest free slot slide down to fill the column from
// there: the client's rule for its use request (0x1C2140), which the server works out again from its own belt and
// holds the request to (0x4C7E30). ids: the unit id in each slot, 0 for none. Returns how many moved (at most 3).
constexpr int kBeltSlots = 16;
constexpr int kBeltColumns = 4;
struct Move {
  uint32_t id = 0xFFFFFFFF;
  uint8_t from = 0;
  uint8_t to = 0;
};
inline int belt_moves(const uint32_t ids[kBeltSlots], int slot, Move out[3]) {
  for (int i = 0; i < 3; ++i) out[i] = Move{};
  if (slot < 0 || slot >= kBeltSlots) return 0;
  int at = slot % kBeltColumns, low = at;
  while (at < slot && ids[at]) at += kBeltColumns;  // the lowest free slot of the column below the one taken
  low = at;
  int n = 0;
  for (; at < kBeltSlots; at += kBeltColumns) {
    if (at == slot || !ids[at]) continue;
    if (n >= 3) break;
    out[n].id = ids[at];
    out[n].from = static_cast<uint8_t>(at);
    out[n].to = static_cast<uint8_t>(low + n * kBeltColumns);
    ++n;
  }
  return n;
}

// The client's use request (0x26, 36 bytes, as its builder 0xED1E0 lays it out and the server's handler 0x4F40C0
// reads it): +0x00 the opcode, +0x01 whether the item goes (the game's ShouldRemoveOnUse), +0x02 the unit id of the
// one who drinks, +0x06 who that is (0 the player, 1 its mercenary), +0x07 0xFF, +0x08 and +0x09 0, +0x0A the item's
// id, +0x0E where it is (0 stored, 2 the belt), +0x0F its page (0 the inventory grid; 0xFF for the belt), +0x10 and
// +0x11 its place (x and y; the belt slot and 0), +0x12 three moves of 6 bytes {u32 id, u8 from, u8 to}, {-1, 0, 0}
// when none: only an item that goes from the belt has any.
constexpr size_t kRequestSize = 0x24;
constexpr uint8_t kRequestOpcode = 0x26;
constexpr uint8_t kTargetPlayer = 0;
constexpr uint8_t kTargetMercenary = 1;
constexpr uint8_t kModeStored = 0;
constexpr uint8_t kModeBelt = 2;
struct Request {
  bool remove = true;
  uint32_t target_id = 0;
  uint8_t target = kTargetPlayer;
  uint32_t item_id = 0;
  uint8_t mode = kModeBelt;
  uint8_t page = 0xFF;
  uint8_t x = 0, y = 0;
  Move moves[3];
};
inline void build_request(uint8_t out[kRequestSize], const Request& r) {
  std::memset(out, 0, kRequestSize);
  out[0x00] = kRequestOpcode;
  out[0x01] = r.remove ? 1 : 0;
  std::memcpy(out + 0x02, &r.target_id, 4);
  out[0x06] = r.target;
  out[0x07] = 0xFF;
  std::memcpy(out + 0x0A, &r.item_id, 4);
  out[0x0E] = r.mode;
  out[0x0F] = r.page;
  out[0x10] = r.x;
  out[0x11] = r.y;
  const bool moves = r.remove && r.mode == kModeBelt;
  for (int i = 0; i < 3; ++i) {
    const Move m = moves ? r.moves[i] : Move{};
    uint8_t* e = out + 0x12 + i * 6;
    std::memcpy(e, &m.id, 4);
    e[4] = m.id == 0xFFFFFFFF ? 0 : m.from;
    e[5] = m.id == 0xFFFFFFFF ? 0 : m.to;
  }
}

// --- the game side ------------------------------------------------------------------------------------------------

void set_services(const D2RL::PluginContext* ctx, const D2RL::DataTableService* tables);
bool has_tables();
// Why the switches cannot work (null when they can): the routines and facts the drinking needs (bind time).
const char* why_not();
const char* why_not_mercenary();

// Server thread (the tick): the potion rows of the Items table and the classes' potion percents, per bank. A bank that
// could not be read is tried again at the next call.
void collect();
bool ready(uint8_t bank);

// Server thread, every tick for the local player: a rejuvenation below its line, a healing potion, a mana potion, the
// mercenary's healing, as their switches ask.
void on_tick(void* game, Unit* player, unsigned tick);
// Server thread, inside the damage hook, for a hit that would kill the local player. now is its life before the hit,
// damage what the hit takes (256ths). Before the hit (its life total in already): a rejuvenation drunk when it leaves
// a point of life, the hit then landing on the life it brings. Returns whether one was drunk.
bool before_lethal_hit(void* game, Unit* player, int64_t now, int64_t damage);
// ... at the hit's end (the game's ExecuteEvents through, the killed flag set: a hit whose total was added up inside
// it): the same rejuvenation drunk, and life set to what it would have been had it been drunk just before the hit.
// True when the kill is to be taken away (the caller clears the record's killed flag before FinalizeDamage reads it).
bool at_lethal_kill(void* game, Unit* player, int64_t now, int64_t damage);
bool lethal_on();  // the rejuvenation switch is on and can work, and a lethal hit can be met
// Whether a lethal hit can be met: the damage hook is in (hooks_game.cpp says so at bind). Without it only the line
// drinks a rejuvenation (the tick).
void set_lethal_hooked(bool hooked);
bool lethal_hooked();
// Server thread, inside the hit hook: the local player's mercenary was hit. Its life is looked at the next tick (and
// once a second besides, for what no hit announces: poison).
void mercenary_hit();

// UI thread (the UI pump): the drink sound of the potions drunk since the last frame, as the client's belt routine plays
// it for a key press. One read of a flag while there is none.
void on_ui();

// What the panel and the console show.
struct Stats {
  unsigned healing = 0, mana = 0, rejuv = 0, saved = 0, mercenary = 0;  // drunk this session (saved: lethal hits)
  unsigned refused = 0;                                                 // requests the game turned down
  // The potions in reach the last time the tick looked (the player's), what one gives you (points; 0 none in reach).
  int healing_in_reach = 0, mana_in_reach = 0, rejuv_in_reach = 0;
  int healing_amount = 0, mana_amount = 0;  // the biggest kind's stream for you, in points
  int life_top = 0;                          // your life's top then (points)
  bool cursor_item = false;                  // an item on the cursor holds every potion back (the game's rule)
};
Stats stats();

}  // namespace d2rcc::potions
