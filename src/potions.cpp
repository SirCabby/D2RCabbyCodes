#include "potions.h"

#include <windows.h>

#include <cstdio>
#include <cstring>

#include "cheats.h"
#include "game.h"
#include "log.h"
#include "mem.h"
#include "sites.h"

namespace d2rcc::potions {
namespace {

enum Kind : uint8_t { kNone = 0, kHealing, kMana, kRejuv, kKinds };
const char* const kKindNames[kKinds] = {"-", "healing", "mana", "rejuvenation"};

// The compiled Items row (Weapons, Armor and Misc in one table): what a potion's use reads of it (0x57ECB0 for one
// over time, 0x57F790 for a rejuvenation; the row is the item's class).
constexpr uint32_t kItemsRowSize = 0x1C0;
constexpr uintptr_t kItemsSpell = 0x94;       // pSpell: 3 a potion over time, 5 a rejuvenation
constexpr uintptr_t kItemsState = 0x98;       // int16: the state its stream is a stat list of
constexpr uintptr_t kItemsStats = 0x9E;       // int16 x3: the stats it gives
constexpr uintptr_t kItemsCalcs = 0xA4;       // u32 x3: their calcs
constexpr uintptr_t kItemsLength = 0xB0;      // u32: the length's calc (frames); none for a rejuvenation
constexpr uintptr_t kItemsType = 0x12E;       // int16: its ItemTypes row
constexpr uintptr_t kItemsDropSound = 0x134;  // int16: the client plays the use sound only when this is set (0x1C34F0)
constexpr uintptr_t kItemsUseSound = 0x136;   // int16
constexpr uintptr_t kItemsQuest = 0x13A;
constexpr uint32_t kNoCalc = 0xFFFFFFFF;
// A class's CharStats row (the row is the class): HealthPotionPercent and ManaPotionPercent, where the game's class
// percents (0x3749A0 / 0x374AD0) read them.
constexpr uint32_t kCharStatsRowSize = 0xD0;
constexpr uintptr_t kHealthPotionPercent = 0xC8;
constexpr uintptr_t kManaPotionPercent = 0xCC;
constexpr int kClasses = 8;
// The stream stat's ItemStatCost row: the shift the amount takes (0x57ECB0: `and 1Fh` of its +0x14).
constexpr uintptr_t kStatShift = 0x14;
// The stats: life and mana (a rejuvenation's), the healing and the mana stream (a potion over time's).
constexpr int kStatLife = 6, kStatMaxLife = 7, kStatMana = 8, kStatMaxMana = 9;
constexpr int kStatManaStream = 26, kStatLifeStream = 74;
constexpr int kSpellStream = 3, kSpellRejuv = 5;

constexpr uint32_t kMaxRows = 4096;
constexpr int kBanks = 4;  // by the unit's data-table bank, 1 classic .. 3 rotw
constexpr int kMaxPotionRows = 64;
constexpr int kMaxReach = 64;          // potions looked at in one pass (the belt's 16 and the inventory grid's)
constexpr unsigned kRetryTicks = 25;   // a refused request: that kind waits a second before it is tried again
constexpr unsigned kLookTicks = 25;    // the panel's count of what is in reach, and the mercenary without a hit

struct Row {
  uint8_t kind = kNone;
  int16_t state = -1;   // a potion over time: its stream's state and stat
  int16_t stat = -1;
  int32_t amount = 0;   // ... its amount (points, before the class percent) and length (frames)
  int32_t frames = 0;
  int shift = 0;        // ... the stream stat's shift
  int32_t life_pct = 0, mana_pct = 0;  // a rejuvenation: its percents of the tops
  int16_t sound = 0;    // the use sound the client plays (0 none)
};

struct PotionBank {
  uint16_t index[kMaxRows] = {};  // an Items row's potion entry plus one, 0 for none
  Row rows[kMaxPotionRows];
  int count = 0;
  int life_pct[kClasses] = {};  // 0: not read (100 is taken)
  int mana_pct[kClasses] = {};
  int16_t state[kKinds] = {-1, -1, -1, -1};  // a kind's stream: its state and stat (healing, mana)
  int16_t stat[kKinds] = {-1, -1, -1, -1};
  void reset() {
    std::memset(index, 0, sizeof(index));
    count = 0;
    for (int c = 0; c < kClasses; ++c) life_pct[c] = mana_pct[c] = 0;
    for (int k = 0; k < kKinds; ++k) state[k] = stat[k] = -1;
  }
};

const D2RL::PluginContext* g_ctx = nullptr;
const D2RL::DataTableService* g_tables = nullptr;
PotionBank g_bank[kBanks];
volatile LONG g_ready[kBanks] = {};
volatile LONG g_warned = 0, g_code_warned = 0, g_mixed_warned = 0;

// Server thread only.
unsigned g_wait[kKinds + 1] = {};  // the tick before which a kind is not tried again (kKinds: the mercenary)
unsigned g_tick = 0;
volatile LONG g_merc_hit = 0;      // the mercenary was hit since the last look
volatile LONG g_sound = 0;         // a drink's sound for the UI thread

// What the panel shows.
volatile LONG g_count[kKinds + 2] = {};  // drunk: per kind, then [kKinds] the mercenary's, [kKinds + 1] lethal saves
volatile LONG g_refused = 0;
volatile LONG g_in_reach[kKinds] = {};
volatile LONG g_best[kKinds] = {};
volatile LONG g_life_top = 0;
volatile LONG g_cursor = 0;
volatile LONG g_logged[kKinds + 2] = {};
volatile LONG g_refused_logged = 0, g_none_logged[kKinds] = {}, g_lethal_logged = 0, g_kill_logged = 0;
volatile LONG g_unseen_logged = 0;
volatile LONG g_lethal_hooked = 0;  // the damage hook is in: a lethal hit can be met

constexpr uint32_t fourcc(const char (&s)[5]) { return D2RL::DataTables::MakeFourCC(s[0], s[1], s[2], s[3]); }

bool on(cheats::Kind k) { return cheats::enabled(k) && !cheats::why_not(k); }

int64_t points(int64_t v) { return v >> 8; }

// A calc's constant out of the bank's code, the bytes copied first (a guarded read).
int64_t constant(const uint8_t* code, size_t size, uint32_t at) {
  if (!code || at == kNoCalc || at >= size) return kNotConstant;
  uint8_t bytes[8] = {};
  const size_t n = size - at < sizeof(bytes) ? size - at : sizeof(bytes);
  if (!mem::copy_from(bytes, reinterpret_cast<uintptr_t>(code) + at, n)) return kNotConstant;
  return calc_constant(bytes, n, 0);
}

template <typename T>
T field(uintptr_t row, uintptr_t off) {
  T v{};
  mem::read_safe(row + off, &v);
  return v;
}

const Row* row_of(Unit* item, uint8_t bank) {
  if (game::unit_type(item) != game::kItem || bank < 1 || bank >= kBanks || !g_ready[bank]) return nullptr;
  const uint32_t row = game::unit_class(item);
  const PotionBank& b = g_bank[bank];
  return row < kMaxRows && b.index[row] ? &b.rows[b.index[row] - 1] : nullptr;
}

// A potion in reach: where it is, its row, what it gives the one it is for (256ths).
struct Potion {
  Unit* item = nullptr;
  int slot = -1;  // a belt slot, or -1 for the inventory grid at x, y
  int x = 0, y = 0;
  const Row* row = nullptr;
  int64_t amount = 0;
};

// The potions of a kind in reach: the belt, slot by slot in the order its keys reach them (row 0 first); the inventory
// grid only when the belt has none of the kind and its switch says so.
int gather(Unit* player, uint8_t bank, uint8_t kind, Potion* out, int cap) {
  int n = 0;
  for (int slot = 0; slot < kBeltSlots && n < cap; ++slot) {
    Unit* item = game::belt_item(player, slot);
    const Row* r = item ? row_of(item, bank) : nullptr;
    if (!r || r->kind != kind) continue;
    out[n].item = item;
    out[n].slot = slot;
    out[n].row = r;
    ++n;
  }
  if (n || !cheats::potions_from_inventory()) return n;
  Unit* items[kMaxReach];
  const size_t m = game::inventory_items(player, items, kMaxReach);
  for (size_t i = 0; i < m && n < cap; ++i) {
    const Row* r = row_of(items[i], bank);
    int x = 0, y = 0;
    if (!r || r->kind != kind || !game::item_place(items[i], &x, &y) || x < 0 || y < 0 || x > 0xFF || y > 0xFF)
      continue;
    out[n].item = items[i];
    out[n].slot = -1;
    out[n].x = x;
    out[n].y = y;
    out[n].row = r;
    ++n;
  }
  return n;
}

int class_percent(const PotionBank& b, Unit* player, bool mana) {
  const uint32_t c = game::unit_class(player);
  return c < kClasses ? (mana ? b.mana_pct[c] : b.life_pct[c]) : 0;
}

// What each potion gives the one it is for: a stream's whole amount (the player's class percent, a mercenary twice),
// a rejuvenation's part of the top of life.
void amounts(Potion* p, int n, const PotionBank& b, Unit* player, bool for_player, int64_t life_top, int64_t* out) {
  for (int i = 0; i < n; ++i) {
    const Row& r = *p[i].row;
    if (r.kind == kRejuv)
      p[i].amount = rejuv_part(life_top, r.life_pct);
    else
      p[i].amount = stream_total(r.amount, r.frames, for_player ? class_percent(b, player, r.kind == kMana) : 0,
                                 for_player, r.shift);
    out[i] = p[i].amount;
  }
}

// What tells a drink from a refusal: the potion gone from its place, or (one that stays: Infinite potions) the one it
// was for with more life, mana or stream than before. The old item is never read after the request: it may be freed.
struct Look {
  int64_t life = 0, mana = 0, healing = 0, mana_stream = 0;
  bool there = false;
};
Look look(void* game, Unit* player, Unit* drinker, const Potion& p, const PotionBank& b) {
  Look l;
  l.life = game::get_stat(drinker, kStatLife);
  l.mana = game::get_stat(drinker, kStatMana);
  l.healing = game::stream_left(game, drinker, b.state[kHealing], b.stat[kHealing]);
  l.mana_stream = game::stream_left(game, drinker, b.state[kMana], b.stat[kMana]);
  if (p.slot >= 0) {
    l.there = game::belt_item(player, p.slot) == p.item;
  } else {
    Unit* items[kMaxReach];
    const size_t m = game::inventory_items(player, items, kMaxReach);
    for (size_t i = 0; i < m && !l.there; ++i) l.there = items[i] == p.item;
  }
  return l;
}

// The client's use request for the potion, as its belt routine (or a right click) builds it, handed to the server's
// handler of it. True when the potion was drunk.
bool drink(void* game, Unit* player, Unit* drinker, uint8_t target, const Potion& p, const PotionBank& b, const char* why) {
  Request r;
  r.remove = game::should_remove_on_use(p.item);
  r.target_id = game::unit_id(drinker);
  r.target = target;
  r.item_id = game::unit_id(p.item);
  if (p.slot >= 0) {
    r.mode = kModeBelt;
    r.page = 0xFF;
    r.x = static_cast<uint8_t>(p.slot);
    r.y = 0;
    if (r.remove) {
      uint32_t ids[kBeltSlots] = {};
      for (int s = 0; s < kBeltSlots; ++s)
        if (Unit* item = game::belt_item(player, s)) ids[s] = game::unit_id(item);
      belt_moves(ids, p.slot, r.moves);
    }
  } else {
    r.mode = kModeStored;
    r.page = 0;
    r.x = static_cast<uint8_t>(p.x);
    r.y = static_cast<uint8_t>(p.y);
  }
  uint8_t request[kRequestSize];
  build_request(request, r);
  const int16_t sound = p.row->sound;
  const uint8_t kind = p.row->kind;
  const uint32_t item_row = game::unit_class(p.item);  // read now: a potion drunk is freed
  const Look before = look(game, player, drinker, p, b);
  const int answer = game::use_item_request(game, player, request);
  const Look after = look(game, player, drinker, p, b);
  const bool drunk = (before.there && !after.there) || after.life > before.life || after.mana > before.mana ||
                     after.healing > before.healing || after.mana_stream > before.mana_stream;
  const char* where = p.slot >= 0 ? "belt slot" : "inventory at";
  if (!drunk) {
    InterlockedIncrement(&g_refused);
    if (log_first(&g_refused_logged, 4, LogLevel::kWarning))
      log_warn("auto potions: the game did not drink the %s potion in %s %d%s%d for %s (%s; its answer %d) - that kind "
               "waits a second",
               kKindNames[kind], where, p.slot >= 0 ? p.slot : p.x, p.slot >= 0 ? "" : ",", p.slot >= 0 ? 0 : p.y,
               target == kTargetMercenary ? "your mercenary" : "you", why, answer);
    return false;
  }
  const int counted = target == kTargetMercenary ? static_cast<int>(kKinds) : static_cast<int>(kind);
  InterlockedIncrement(&g_count[counted]);
  // A potion over time drunk while none of its kind ran: its stream is what keeps the next one back (potions.h wanted).
  // When it does not show where the triggers read it (a game build whose stat lists are not read right, a request the
  // game took without healing), the one who drank waits the potion's own length instead, the most its stream can run:
  // without that, a reading of nothing to come drinks one a frame until none is left (a report of 2026-11-09, on 1.5.1).
  if (kind == kHealing || kind == kMana) {
    const bool seen = kind == kHealing ? after.healing > before.healing : after.mana_stream > before.mana_stream;
    if (!seen) {
      const int waits = target == kTargetMercenary ? static_cast<int>(kKinds) : static_cast<int>(kind);
      const unsigned until = g_tick + static_cast<unsigned>(p.row->frames) + 1;
      if (static_cast<int>(until - g_wait[waits]) > 0) g_wait[waits] = until;
      if (log_first(&g_unseen_logged, 3, LogLevel::kWarning)) {
        char seen_as[320];
        game::describe_stream(game, drinker, b.state[kind], b.stat[kind], seen_as, sizeof(seen_as));
        log_warn("auto potions: the %s potion just drunk for %s (row %u, %d over %d frames) shows no stream where what is "
                 "still to come is read: %s; life %lld -> %lld, mana %lld -> %lld, the potion %s - %s waits the "
                 "potion's length after each such drink",
                 kKindNames[kind], target == kTargetMercenary ? "your mercenary" : "you", item_row, p.row->amount,
                 p.row->frames, seen_as, static_cast<long long>(points(before.life)),
                 static_cast<long long>(points(after.life)), static_cast<long long>(points(before.mana)),
                 static_cast<long long>(points(after.mana)), after.there ? "still in its place" : "gone",
                 target == kTargetMercenary ? "the mercenary" : "that kind");
      }
    }
  }
  if (sound > 0) InterlockedExchange(&g_sound, sound);
  if (log_first(&g_logged[counted], 6))
    logf("auto potions: drank a %s potion (row %u, %s %d%s%d) for %s: %s; life %lld -> %lld, mana %lld -> %lld, "
         "healing to come %lld -> %lld, mana to come %lld -> %lld%s",
         kKindNames[kind], item_row, where, p.slot >= 0 ? p.slot : p.x, p.slot >= 0 ? "" : ",",
         p.slot >= 0 ? 0 : p.y, target == kTargetMercenary ? "your mercenary" : "you", why,
         static_cast<long long>(points(before.life)), static_cast<long long>(points(after.life)),
         static_cast<long long>(points(before.mana)), static_cast<long long>(points(after.mana)),
         static_cast<long long>(points(before.healing)), static_cast<long long>(points(after.healing)),
         static_cast<long long>(points(before.mana_stream)), static_cast<long long>(points(after.mana_stream)),
         r.remove ? "" : " (the potion stays: Infinite potions)");
  return true;
}

void note_none(uint8_t kind, const char* who) {
  if (log_first(&g_none_logged[kind], 2))
    logf("auto potions: %s would drink a %s potion now, but none is in %s", who, kKindNames[kind],
         cheats::potions_from_inventory() ? "the belt or the inventory" : "the belt");
}

// A healing or mana potion for the player, as its trigger asks. now and top in 256ths.
void top_up(void* game, Unit* player, const PotionBank& b, uint8_t kind, int64_t now, int64_t top) {
  if (g_tick < g_wait[kind] || top <= 0 || now >= top || b.state[kind] < 0) return;
  const When when = static_cast<When>(kind == kMana ? cheats::mana_when() : cheats::healing_when());
  const int value = when == When::kBelowPercent ? (kind == kMana ? cheats::mana_percent() : cheats::healing_percent())
                    : when == When::kBelowPoints ? (kind == kMana ? cheats::mana_points() : cheats::healing_points())
                                                 : 0;
  // Asked first without what is to come (it only adds) and with the least any row of the kind gives you: when no potion
  // is wanted then, nothing more is read. Nothing in reach at the last count (once a second): the belt is not looked at
  // again before the next.
  const int pct = class_percent(b, player, kind == kMana);
  int64_t least = 0;
  for (int i = 0; i < b.count; ++i) {
    const Row& r = b.rows[i];
    const int64_t a = r.kind == kind ? stream_total(r.amount, r.frames, pct, true, r.shift) : 0;
    if (a > 0 && (!least || a < least)) least = a;
  }
  if (!least || !wanted(when, value, now, top, 0, least)) return;
  if (!g_in_reach[kind] && (g_tick % kLookTicks) != 0) return;
  const int64_t to_come = game::stream_left(game, player, b.state[kind], b.stat[kind]);
  Potion reach[kMaxReach];
  int64_t give[kMaxReach];
  const int n = gather(player, game::unit_table_bank(player), kind, reach, kMaxReach);
  amounts(reach, n, b, player, true, 0, give);
  int64_t smallest = 0;
  for (int i = 0; i < n; ++i)
    if (give[i] > 0 && (!smallest || give[i] < smallest)) smallest = give[i];
  if (!wanted(when, value, now, top, to_come, smallest > 0 ? smallest : 1)) return;
  if (!n) {
    note_none(kind, "you");
    return;
  }
  const int pick = choose(give, static_cast<size_t>(n), room_left(now, top, to_come));
  if (pick < 0) return;
  char why[96];
  std::snprintf(why, sizeof(why), "%s %lld of %lld with %lld to come, the potion's %lld", kind == kMana ? "mana" : "life",
                static_cast<long long>(points(now)), static_cast<long long>(points(top)),
                static_cast<long long>(points(to_come)), static_cast<long long>(points(give[pick])));
  if (!drink(game, player, player, kTargetPlayer, reach[pick], b, why)) g_wait[kind] = g_tick + kRetryTicks;
}

// A rejuvenation for the player below its line of life (what is to come not counted: a stream is slow).
void rejuv_line(void* game, Unit* player, const PotionBank& b, int64_t now, int64_t top) {
  const int pct = cheats::rejuv_below_percent();
  if (pct <= 0 || g_tick < g_wait[kRejuv] || top <= 0) return;
  const int64_t line = top * pct / 100;
  if (now >= line || (!g_in_reach[kRejuv] && (g_tick % kLookTicks) != 0)) return;
  Potion reach[kMaxReach];
  int64_t give[kMaxReach];
  const int n = gather(player, game::unit_table_bank(player), kRejuv, reach, kMaxReach);
  if (!n) {
    note_none(kRejuv, "you");
    return;
  }
  amounts(reach, n, b, player, true, top, give);
  const int pick = choose_rejuv(give, static_cast<size_t>(n), now, line);
  if (pick < 0) return;
  char why[96];
  std::snprintf(why, sizeof(why), "life %lld of %lld, below %d%%", static_cast<long long>(points(now)),
                static_cast<long long>(points(top)), pct);
  if (!drink(game, player, player, kTargetPlayer, reach[pick], b, why)) g_wait[kRejuv] = g_tick + kRetryTicks;
}

// The mercenary's life below its line (what is to come counted): a healing potion, the biggest that fits; with none in
// reach, a rejuvenation.
void mercenary(void* game, Unit* player, const PotionBank& b) {
  if (g_tick < g_wait[kKinds]) return;
  Unit* merc = game::pet_of_type(game, player, sites::requirement_facts().mercenary_pet);
  if (!merc || game::unit_is_dead(merc)) return;
  const int64_t now = game::get_stat(merc, kStatLife), top = game::get_stat(merc, kStatMaxLife);
  const int pct = cheats::merc_potion_percent();
  if (top <= 0 || now <= 0 || now >= top) return;
  const int64_t to_come = game::stream_left(game, merc, b.state[kHealing], b.stat[kHealing]);
  if (!wanted(When::kBelowPercent, pct, now, top, to_come, 1)) return;
  Potion reach[kMaxReach];
  int64_t give[kMaxReach];
  const uint8_t bank = game::unit_table_bank(player);
  int n = gather(player, bank, kHealing, reach, kMaxReach);
  int pick = -1;
  if (n) {
    amounts(reach, n, b, player, false, top, give);
    pick = choose(give, static_cast<size_t>(n), room_left(now, top, to_come));
  } else if ((n = gather(player, bank, kRejuv, reach, kMaxReach)) != 0) {
    amounts(reach, n, b, player, false, top, give);
    pick = choose_rejuv(give, static_cast<size_t>(n), now + to_come, top * pct / 100);
  } else {
    note_none(kHealing, "your mercenary");
  }
  if (pick < 0) return;
  char why[96];
  std::snprintf(why, sizeof(why), "its life %lld of %lld with %lld to come, below %d%%",
                static_cast<long long>(points(now)), static_cast<long long>(points(top)),
                static_cast<long long>(points(to_come)), pct);
  if (!drink(game, player, merc, kTargetMercenary, reach[pick], b, why)) g_wait[kKinds] = g_tick + kRetryTicks;
}

// The panel's counts: what is in reach of each kind and the most one gives you.
void count_reach(Unit* player, const PotionBank& b, int64_t life_top) {
  for (uint8_t k = kHealing; k < kKinds; ++k) {
    Potion reach[kMaxReach];
    int64_t give[kMaxReach];
    const int n = gather(player, game::unit_table_bank(player), k, reach, kMaxReach);
    amounts(reach, n, b, player, true, life_top, give);
    int64_t best = 0;
    for (int i = 0; i < n; ++i) best = give[i] > best ? give[i] : best;
    InterlockedExchange(&g_in_reach[k], n);
    InterlockedExchange(&g_best[k], static_cast<LONG>(points(best)));
  }
  InterlockedExchange(&g_life_top, static_cast<LONG>(points(life_top)));
}

// The smallest rejuvenation in reach that saves the player from a hit, as if drunk just before it.
bool saving_rejuv(Unit* player, const PotionBank& b, int64_t now, int64_t top, int64_t damage, Potion* out) {
  Potion reach[kMaxReach];
  int64_t give[kMaxReach];
  const int n = gather(player, game::unit_table_bank(player), kRejuv, reach, kMaxReach);
  amounts(reach, n, b, player, true, top, give);
  const int pick = choose_saving(give, static_cast<size_t>(n), now, top, damage);
  if (pick < 0) {
    if (log_first(&g_lethal_logged, 4))
      logf("auto potions: a hit of %lld would kill you (life %lld of %lld) and %s", static_cast<long long>(points(damage)),
           static_cast<long long>(points(now)), static_cast<long long>(points(top)),
           n ? "no rejuvenation in reach is enough against it" : "no rejuvenation is in reach");
    return false;
  }
  *out = reach[pick];
  return true;
}

}  // namespace

void set_services(const D2RL::PluginContext* ctx, const D2RL::DataTableService* tables) {
  g_ctx = ctx;
  g_tables = tables;
}

bool has_tables() { return g_tables && g_tables->getTable; }

const char* why_not() {
  if (!game::has_potion_drinking()) return "the game's use-item request or the belt not found";
  if (!has_tables()) return "the loader's data tables are not available";
  return nullptr;
}

const char* why_not_mercenary() {
  if (const char* why = why_not()) return why;
  if (!game::has_pet_of_type() || sites::requirement_facts().mercenary_pet <= 0)
    return "the game's lookup of a player's mercenary not found";
  return nullptr;
}

void collect() {
  using namespace D2RL::DataTables;
  if (!g_ctx || !has_tables()) return;
  for (int bi = 1; bi < kBanks; ++bi) {
    if (g_ready[bi]) continue;
    const Bank bank = static_cast<Bank>(bi);
    TableView items{};
    items.structSize = TableViewSize;
    if (g_tables->getTable(g_ctx, bank, TableId::Items, &items) != Result::Success || !items.rows || !items.rowCount)
      continue;
    if (items.rowSize != kItemsRowSize) {
      if (log_once(&g_warned, LogLevel::kWarning))
        log_warn("auto potions: the Items rows are %u bytes, not %u - the potions are not known", items.rowSize,
                 kItemsRowSize);
      continue;
    }
    size_t code_size = 0;
    const uint8_t* code = game::calc_code(static_cast<uint8_t>(bi), &code_size);
    if (!code) {
      if (log_once(&g_code_warned, LogLevel::kWarning))
        log_warn("auto potions: bank %d's calc code is not readable - the potions' amounts are not known yet", bi);
      continue;
    }
    // The potion types by their codes (a rejuvenation's type counts as a healing and a mana potion's too: only its own
    // row's type is asked here).
    int32_t types[kKinds] = {-1, -1, -1, -1};
    const uint32_t codes[kKinds] = {0, fourcc("hpot"), fourcc("mpot"), fourcc("rpot")};
    for (int k = kHealing; k < kKinds; ++k) {
      RowView row{};
      row.structSize = RowViewSize;
      if (g_tables->findRowByCode &&
          g_tables->findRowByCode(g_ctx, bank, TableId::ItemTypes, codes[k], &row) == Result::Success)
        types[k] = static_cast<int32_t>(row.rowIndex);
    }
    TableView stats{};
    stats.structSize = TableViewSize;
    const bool have_stats = g_tables->getTable(g_ctx, bank, TableId::ItemStatCost, &stats) == Result::Success &&
                            stats.rows && stats.rowSize > kStatShift;
    PotionBank& b = g_bank[bi];
    b.reset();
    const uint32_t n = items.rowCount < kMaxRows ? items.rowCount : kMaxRows;
    const uintptr_t rows = reinterpret_cast<uintptr_t>(items.rows);
    for (uint32_t i = 0; i < n && b.count < kMaxPotionRows; ++i) {
      const uintptr_t row = rows + static_cast<uintptr_t>(i) * items.rowSize;
      const int16_t type = field<int16_t>(row, kItemsType);
      if (field<uint8_t>(row, kItemsQuest) || type < 0) continue;
      uint8_t kind = kNone;
      for (int k = kHealing; k < kKinds; ++k)
        if (types[k] >= 0 && type == types[k]) kind = static_cast<uint8_t>(k);
      if (kind == kNone) continue;
      Row r;
      r.kind = kind;
      const int32_t spell = field<int32_t>(row, kItemsSpell);
      const int16_t stat1 = field<int16_t>(row, kItemsStats);
      if (kind == kRejuv) {
        // Life and mana, their calcs the percents of the tops.
        for (int s = 0; s < 3; ++s) {
          const int16_t stat = field<int16_t>(row, kItemsStats + s * 2);
          const int64_t v = constant(code, code_size, field<uint32_t>(row, kItemsCalcs + s * 4));
          if (v <= 0 || v == kNotConstant || v > 1000) continue;
          if (stat == kStatLife) r.life_pct = static_cast<int32_t>(v);
          if (stat == kStatMana) r.mana_pct = static_cast<int32_t>(v);
        }
        if (spell != kSpellRejuv || r.life_pct <= 0) continue;
      } else {
        const int64_t amount = constant(code, code_size, field<uint32_t>(row, kItemsCalcs));
        const int64_t frames = constant(code, code_size, field<uint32_t>(row, kItemsLength));
        const int want = kind == kHealing ? kStatLifeStream : kStatManaStream;
        r.state = field<int16_t>(row, kItemsState);
        r.stat = stat1;
        if (spell != kSpellStream || stat1 != want || r.state < 0 || amount <= 0 || amount == kNotConstant ||
            amount > 0xFFFF || frames <= 0 || frames == kNotConstant || frames > 0xFFFF)
          continue;
        r.amount = static_cast<int32_t>(amount);
        r.frames = static_cast<int32_t>(frames);
        if (have_stats && static_cast<uint32_t>(stat1) < stats.rowCount)
          r.shift = field<uint8_t>(reinterpret_cast<uintptr_t>(stats.rows) +
                                       static_cast<uintptr_t>(stat1) * stats.rowSize + kStatShift,
                                   0) &
                    0x1F;
        if (b.state[kind] < 0) {
          b.state[kind] = r.state;
          b.stat[kind] = r.stat;
        } else if (b.state[kind] != r.state || b.stat[kind] != r.stat) {
          if (log_once(&g_mixed_warned, LogLevel::kWarning))
            log_warn("auto potions: the %s potions do not all share one state and stat (%d/%d and %d/%d): what is "
                     "to come is read from the first's",
                     kKindNames[kind], b.state[kind], b.stat[kind], r.state, r.stat);
        }
      }
      if (field<int16_t>(row, kItemsDropSound) > 0) r.sound = field<int16_t>(row, kItemsUseSound);
      b.rows[b.count] = r;
      b.index[i] = static_cast<uint16_t>(++b.count);
    }
    TableView chars{};
    chars.structSize = TableViewSize;
    if (g_tables->getTable(g_ctx, bank, TableId::CharStats, &chars) == Result::Success && chars.rows &&
        chars.rowSize == kCharStatsRowSize) {
      for (uint32_t c = 0; c < chars.rowCount && c < static_cast<uint32_t>(kClasses); ++c) {
        const uintptr_t row = reinterpret_cast<uintptr_t>(chars.rows) + c * chars.rowSize;
        const int32_t life = field<int32_t>(row, kHealthPotionPercent), mana = field<int32_t>(row, kManaPotionPercent);
        b.life_pct[c] = life > 0 && life <= 1000 ? life : 0;
        b.mana_pct[c] = mana > 0 && mana <= 1000 ? mana : 0;
      }
    }
    int counts[kKinds] = {};
    for (int i = 0; i < b.count; ++i) ++counts[b.rows[i].kind];
    InterlockedExchange(&g_ready[bi], 1);
    logf("auto potions: bank %d: %d healing, %d mana and %d rejuvenation potions among %u Items rows (the healing "
         "stream state %d stat %d, the mana stream state %d stat %d); class percents life %d/%d/%d/%d/%d/%d/%d/%d, "
         "mana %d/%d/%d/%d/%d/%d/%d/%d",
         bi, counts[kHealing], counts[kMana], counts[kRejuv], n, b.state[kHealing], b.stat[kHealing], b.state[kMana],
         b.stat[kMana], b.life_pct[0], b.life_pct[1], b.life_pct[2], b.life_pct[3], b.life_pct[4], b.life_pct[5],
         b.life_pct[6], b.life_pct[7], b.mana_pct[0], b.mana_pct[1], b.mana_pct[2], b.mana_pct[3], b.mana_pct[4],
         b.mana_pct[5], b.mana_pct[6], b.mana_pct[7]);
    // Each potion's amount and length as the rows give them (a D2RMM mod may change them: shorter streams are drunk
    // after one another sooner).
    char list[512];
    size_t at = 0;
    for (int k = kHealing; k < kKinds && at < sizeof(list); ++k) {
      int w = std::snprintf(list + at, sizeof(list) - at, "%s%s", k == kHealing ? "" : "; ", kKindNames[k]);
      at += w > 0 ? static_cast<size_t>(w) : 0;
      for (int i = 0; i < b.count && at < sizeof(list); ++i) {
        const Row& r = b.rows[i];
        if (r.kind != k) continue;
        w = k == kRejuv ? std::snprintf(list + at, sizeof(list) - at, " %d%%/%d%%", r.life_pct, r.mana_pct)
                        : std::snprintf(list + at, sizeof(list) - at, " %d/%d", r.amount, r.frames);
        at += w > 0 ? static_cast<size_t>(w) : 0;
      }
    }
    logf("auto potions: bank %d's potions (amount over frames; a rejuvenation's life and mana): %s", bi, list);
  }
}

bool ready(uint8_t bank) { return bank >= 1 && bank < kBanks && g_ready[bank] != 0; }

bool lethal_on() { return g_lethal_hooked && on(cheats::kAutoRejuv); }
void set_lethal_hooked(bool hooked) { InterlockedExchange(&g_lethal_hooked, hooked ? 1 : 0); }
bool lethal_hooked() { return g_lethal_hooked != 0; }

void mercenary_hit() { InterlockedExchange(&g_merc_hit, 1); }

void on_tick(void* game, Unit* player, unsigned tick) {
  g_tick = tick;
  const bool healing = on(cheats::kAutoHealing), mana = on(cheats::kAutoMana), rejuv = on(cheats::kAutoRejuv),
             merc = on(cheats::kAutoMercPotions);
  if (!healing && !mana && !rejuv && !merc) return;
  const uint8_t bank = game::unit_table_bank(player);
  if (!ready(bank)) {
    if ((tick % 125) == 1) collect();
    if (!ready(bank)) return;
  }
  const PotionBank& b = g_bank[bank];
  // The game drinks nothing while an item is on the cursor (its belt routine and its request handler both refuse),
  // and nothing is drunk in town or while dead.
  const bool cursor = game::holds_cursor_item(player);
  InterlockedExchange(&g_cursor, cursor ? 1 : 0);
  const int64_t life_top = game::get_stat(player, kStatMaxLife);
  if ((tick % kLookTicks) == 0) count_reach(player, b, life_top);
  if (cursor || game::unit_is_dead(player) || game::in_town()) return;
  if (rejuv) rejuv_line(game, player, b, game::get_stat(player, kStatLife), life_top);
  if (healing) top_up(game, player, b, kHealing, game::get_stat(player, kStatLife), life_top);
  if (mana) top_up(game, player, b, kMana, game::get_stat(player, kStatMana), game::get_stat(player, kStatMaxMana));
  if (merc && (InterlockedExchange(&g_merc_hit, 0) || (tick % kLookTicks) == 0)) mercenary(game, player, b);
}

bool before_lethal_hit(void* game, Unit* player, int64_t now, int64_t damage) {
  const uint8_t bank = game::unit_table_bank(player);
  if (!lethal_on() || !ready(bank) || game::holds_cursor_item(player)) return false;
  const PotionBank& b = g_bank[bank];
  const int64_t top = game::get_stat(player, kStatMaxLife);
  Potion p;
  if (!saving_rejuv(player, b, now, top, damage, &p)) return false;
  char why[96];
  std::snprintf(why, sizeof(why), "a hit of %lld would kill you at %lld life", static_cast<long long>(points(damage)),
                static_cast<long long>(points(now)));
  if (!drink(game, player, player, kTargetPlayer, p, b, why)) return false;
  InterlockedIncrement(&g_count[kKinds + 1]);
  cheats::note("Rejuvenation: drunk before a hit of %lld that would have killed you", static_cast<long long>(points(damage)));
  return true;
}

bool at_lethal_kill(void* game, Unit* player, int64_t now, int64_t damage) {
  const uint8_t bank = game::unit_table_bank(player);
  if (!lethal_on() || !ready(bank) || game::holds_cursor_item(player)) return false;
  const PotionBank& b = g_bank[bank];
  const int64_t top = game::get_stat(player, kStatMaxLife);
  Potion p;
  if (!saving_rejuv(player, b, now, top, damage, &p)) return false;
  // The hit has taken the life already: the rejuvenation brings its part from there, and life is set to what it would
  // have been had it been drunk just before the hit (what it brought, a Blood Golem's share taken, capped at the top).
  const int64_t left = game::get_stat(player, kStatLife);
  char why[96];
  std::snprintf(why, sizeof(why), "a hit of %lld killed you at %lld life", static_cast<long long>(points(damage)),
                static_cast<long long>(points(now)));
  if (!drink(game, player, player, kTargetPlayer, p, b, why)) return false;
  const int64_t brought = game::get_stat(player, kStatLife) - left;
  const int64_t after = life_after(now, top, brought > 0 ? brought : 0, damage);
  if (after < kOneLife) {
    game::set_stat(player, kStatLife, static_cast<int32_t>(left));
    if (log_first(&g_kill_logged, 4))
      logf("auto potions: the rejuvenation brought %lld life, not enough against the hit of %lld: the kill stands",
           static_cast<long long>(points(brought)), static_cast<long long>(points(damage)));
    return false;
  }
  game::set_stat(player, kStatLife, static_cast<int32_t>(after));
  InterlockedIncrement(&g_count[kKinds + 1]);
  if (log_first(&g_kill_logged, 4))
    logf("auto potions: a kill taken away at the hit's end: the rejuvenation as if drunk before the hit of %lld, life "
         "%lld (it brought %lld)",
         static_cast<long long>(points(damage)), static_cast<long long>(points(after)),
         static_cast<long long>(points(brought)));
  cheats::note("Rejuvenation: drunk against a hit of %lld that would have killed you", static_cast<long long>(points(damage)));
  return true;
}

void on_ui() {
  if (!g_sound) return;
  const LONG sound = InterlockedExchange(&g_sound, 0);
  if (sound > 0) game::play_sound(static_cast<int>(sound));
}

Stats stats() {
  Stats s;
  s.healing = static_cast<unsigned>(g_count[kHealing]);
  s.mana = static_cast<unsigned>(g_count[kMana]);
  s.rejuv = static_cast<unsigned>(g_count[kRejuv]);
  s.mercenary = static_cast<unsigned>(g_count[kKinds]);
  s.saved = static_cast<unsigned>(g_count[kKinds + 1]);
  s.refused = static_cast<unsigned>(g_refused);
  s.healing_in_reach = g_in_reach[kHealing];
  s.mana_in_reach = g_in_reach[kMana];
  s.rejuv_in_reach = g_in_reach[kRejuv];
  s.healing_amount = g_best[kHealing];
  s.mana_amount = g_best[kMana];
  s.life_top = g_life_top;
  s.cursor_item = g_cursor != 0;
  return s;
}

}  // namespace d2rcc::potions
