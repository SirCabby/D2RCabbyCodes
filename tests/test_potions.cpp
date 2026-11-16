// Auto potions (src/potions.h): the rules - a calc's constant, what a potion's stream comes to, when a potion is wanted
// and which one, a rejuvenation against a lethal hit, the belt's slide-down and the use request - and, when the game's
// tables are at hand (D2RCC_EXCEL = the loader's compiled excel folder, where its txt copies lie too), the compiled
// rows the plugin reads held to the txt: every potion's pSpell, state, stats, calcs (decoded from itemscode.bin) and
// sounds in misc.bin, the classes' potion percents in charstats.bin, the stream stats' shift in itemstatcost.bin.
// The belt's slide-down and the request bytes were also held to the game's own code over the dump (the client's
// slide-down 0x1C2140, its request builder 0xED1E0 and the server's check 0x4C7E30, all 65,535 belt layouts and every
// slot of each: the record, auto potions); the cases here keep the rule as it was found.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "potions.h"

using namespace d2rcc::potions;

static int g_failures = 0;
#define CHECK(cond)                                                     \
  do {                                                                  \
    if (!(cond)) {                                                      \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
      ++g_failures;                                                     \
    }                                                                   \
  } while (0)

template <typename T>
static T at(const std::vector<uint8_t>& d, size_t offset) {
  T v{};
  if (offset + sizeof(T) <= d.size()) std::memcpy(&v, d.data() + offset, sizeof(T));
  return v;
}

static std::vector<uint8_t> file(const std::string& path) {
  std::ifstream f(path, std::ios::binary);
  return f ? std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>())
           : std::vector<uint8_t>{};
}

// The rows of a compiled table (a D2RLBIN file has one or more tables: the one with rows of this size).
static bool rows_of(const std::string& path, uint32_t row_size, std::vector<uint8_t>* rows, uint32_t* count) {
  const std::vector<uint8_t> d = file(path);
  if (d.size() < 0x60 || std::memcmp(d.data(), "D2RLBIN", 7) != 0) return false;
  const uint32_t tables = at<uint32_t>(d, 0x3C), size = at<uint32_t>(d, 0x40);
  for (uint32_t t = tables; t + 0x50 <= tables + size; t += 0x50) {
    const uint32_t n = at<uint32_t>(d, t + 12), each = at<uint32_t>(d, t + 16), where = at<uint32_t>(d, t + 36);
    if (each != row_size || static_cast<uint64_t>(where) + static_cast<uint64_t>(n) * each > d.size()) continue;
    rows->assign(d.begin() + where, d.begin() + where + static_cast<size_t>(n) * each);
    *count = n;
    return true;
  }
  return false;
}

// A txt table: its rows split on tabs (the header first), the trailing "\r" taken off.
static std::vector<std::vector<std::string>> tsv(const std::string& path) {
  std::vector<std::vector<std::string>> out;
  std::ifstream f(path, std::ios::binary);
  std::string line;
  while (std::getline(f, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::vector<std::string> cells;
    std::stringstream ss(line);
    std::string cell;
    while (std::getline(ss, cell, '\t')) cells.push_back(cell);
    if (!line.empty() && line.back() == '\t') cells.push_back("");
    out.push_back(cells);
  }
  return out;
}

static int column(const std::vector<std::string>& header, const char* name) {
  for (size_t i = 0; i < header.size(); ++i)
    if (header[i] == name) return static_cast<int>(i);
  return -1;
}

static std::string cell(const std::vector<std::string>& row, int c) {
  return c >= 0 && static_cast<size_t>(c) < row.size() ? row[c] : std::string();
}

// A txt's row names in order: a row's index is its id, the "Expansion" divider (which is not compiled) left out. A row
// without a name (sounds' first, ItemTypes' "Any") still takes its id.
static std::map<std::string, int> ids_of(const std::vector<std::vector<std::string>>& t, const char* name_column) {
  std::map<std::string, int> ids;
  if (t.empty()) return ids;
  const int c = column(t[0], name_column);
  int id = 0;
  for (size_t i = 1; i < t.size(); ++i) {
    if (t[i].empty() || cell(t[i], 0) == "Expansion") continue;
    const std::string n = cell(t[i], c);
    if (!n.empty()) ids.emplace(n, id);
    ++id;
  }
  return ids;
}

static void rules() {
  // A calc's constant: one push and the end.
  const uint8_t c[] = {0x07, 0x1E, 0x00, 0x08, 0xC0, 0x00, 0x00, 0x09, 0x10, 0x27, 0x00, 0x00, 0x00,
                       0x07, 0xFF, 0x00, 0x07, 0x05, 0x01, 0x08, 0x40};
  CHECK(calc_constant(c, sizeof(c), 0) == 30);
  CHECK(calc_constant(c, sizeof(c), 3) == 192);
  CHECK(calc_constant(c, sizeof(c), 7) == 10000);
  CHECK(calc_constant(c, sizeof(c), 13) == -1);              // a signed byte
  CHECK(calc_constant(c, sizeof(c), 16) == kNotConstant);    // a push followed by more than the end
  CHECK(calc_constant(c, sizeof(c), 19) == kNotConstant);    // cut short
  CHECK(calc_constant(c, sizeof(c), sizeof(c)) == kNotConstant);
  CHECK(calc_constant(c, sizeof(c), 2) == kNotConstant);     // the end alone

  // What a stream comes to (256ths): the amount in 256ths times the class percent, spread a whole number a frame.
  CHECK(stream_total(320, 256, 100, true) == 320 * 256);             // Super Healing, a Sorceress: 320
  CHECK(stream_total(320, 256, 200, true) == 640 * 256);             // ... a Barbarian: 640
  CHECK(stream_total(30, 192, 100, true) == 30 * 256);               // Minor Healing: 40 a frame, whole
  CHECK(stream_total(100, 171, 150, true) == 38400 / 171 * 171);     // Healing, 150%: 224 a frame, 38,304
  CHECK(stream_total(250, 128, 200, true) == 500 * 256);             // Super Mana, 200%: 500
  CHECK(stream_total(320, 256, 0, true) == 320 * 256);               // a percent not read counts 100
  CHECK(stream_total(320, 256, 150, false) == 640 * 256);            // a mercenary: twice, no class
  CHECK(stream_total(0, 256, 100, true) == 0 && stream_total(30, 0, 100, true) == 0);
  CHECK(stream_total(30, 192, 100, true, 8) == (30 << 16) / 192 * 192);  // a stat with a shift (none of the potions')
  CHECK(rejuv_part(1000 << 8, 35) == 350 << 8 && rejuv_part(999 << 8, 100) == 999 << 8 && rejuv_part(0, 35) == 0);

  // When a potion is wanted (256ths): life 600 of 1000, nothing to come.
  const int64_t top = 1000 << 8;
  CHECK(wanted(When::kFits, 0, 600 << 8, top, 0, 400 << 8));    // 400 missing holds a 400 potion
  CHECK(!wanted(When::kFits, 0, 601 << 8, top, 0, 400 << 8));   // ... 399 does not
  CHECK(!wanted(When::kFits, 0, 300 << 8, top, 300 << 8, 500 << 8));  // a potion running: none, room or not
  CHECK(!wanted(When::kFits, 0, 300 << 8, top, 1, 500 << 8));
  CHECK(wanted(When::kFits, 0, 300 << 8, top, 0, 500 << 8));          // ... once it is over
  CHECK(!wanted(When::kFits, 0, 0, top, 0, 2000 << 8));          // a potion bigger than the whole life never fits
  CHECK(wanted(When::kBelowPercent, 50, 499 << 8, top, 0, 1));
  CHECK(!wanted(When::kBelowPercent, 50, 500 << 8, top, 0, 1));
  CHECK(!wanted(When::kBelowPercent, 50, 400 << 8, top, 100 << 8, 1));  // 400 + 100 to come reaches the line
  CHECK(!wanted(When::kBelowPercent, 90, 100 << 8, top, 60 << 8, 1));   // ... and one far below it waits too
  CHECK(!wanted(When::kBelowPoints, 900, 100 << 8, top, 1, 1));
  CHECK(wanted(When::kBelowPoints, 300, 299 << 8, top, 0, 1));
  CHECK(!wanted(When::kBelowPoints, 300, 200 << 8, top, 100 << 8, 1));
  CHECK(!wanted(When::kBelowPercent, 99, top, top, 0, 1));       // full: never
  CHECK(room_left(900 << 8, top, 200 << 8) == 0 && room_left(500 << 8, top, 100 << 8) == 400 << 8);

  // Which: the biggest that fits the room, else the smallest; the first of equals.
  const int64_t give[] = {100, 300, 300, 200, 0};
  CHECK(choose(give, 5, 350) == 1);
  CHECK(choose(give, 5, 250) == 3);
  CHECK(choose(give, 5, 50) == 0);
  CHECK(choose(give, 5, 1000) == 1);
  CHECK(choose(give, 0, 1000) == -1);
  const int64_t none[] = {0, 0};
  CHECK(choose(none, 2, 1000) == -1);

  // A rejuvenation against a hit, as if drunk just before it: life 200 of 1000, a 35% one brings 350, a full one 1000.
  CHECK(life_after(200 << 8, top, 350 << 8, 500 << 8) == 50 << 8);
  CHECK(life_after(900 << 8, top, 350 << 8, 500 << 8) == 500 << 8);  // capped at the top first
  const int64_t rejuvs[] = {1000 << 8, 350 << 8};
  CHECK(choose_saving(rejuvs, 2, 200 << 8, top, 500 << 8) == 1);    // the 35% one is enough
  CHECK(choose_saving(rejuvs, 2, 200 << 8, top, 700 << 8) == 0);    // only the full one is
  CHECK(choose_saving(rejuvs, 2, 200 << 8, top, 1000 << 8) == -1);  // none is: none spent
  CHECK(choose_saving(rejuvs, 2, 200 << 8, top, 549 << 8) == 1);        // a whole point of life left is enough
  CHECK(choose_saving(rejuvs, 2, 200 << 8, top, (549 << 8) + 1) == 0);  // less is death (the game floors it to 0)
  // ... below the line: the smallest that brings life back to it, else the biggest.
  CHECK(choose_rejuv(rejuvs, 2, 100 << 8, 400 << 8) == 1);
  CHECK(choose_rejuv(rejuvs, 2, 100 << 8, 500 << 8) == 0);
  CHECK(choose_rejuv(rejuvs, 1, 0, 2000 << 8) == 0);
}

static void belt() {
  // A full belt, slot 0 taken: the column's three above slide down one row each.
  uint32_t full[kBeltSlots];
  for (int s = 0; s < kBeltSlots; ++s) full[s] = 1000 + s;
  Move m[3];
  CHECK(belt_moves(full, 0, m) == 3);
  CHECK(m[0].id == 1004 && m[0].from == 4 && m[0].to == 0);
  CHECK(m[1].id == 1008 && m[1].from == 8 && m[1].to == 4);
  CHECK(m[2].id == 1012 && m[2].from == 12 && m[2].to == 8);
  // The top of a column: nothing moves.
  CHECK(belt_moves(full, 13, m) == 0 && m[0].id == 0xFFFFFFFF);
  // A gap below the slot taken: what is above the gap fills the column from there.
  uint32_t gap[kBeltSlots] = {};
  gap[5] = 1005;
  gap[9] = 1009;  // taken
  gap[13] = 1013;
  CHECK(belt_moves(gap, 9, m) == 2);
  CHECK(m[0].id == 1005 && m[0].from == 5 && m[0].to == 1);
  CHECK(m[1].id == 1013 && m[1].from == 13 && m[1].to == 5);
  CHECK(belt_moves(gap, 16, m) == 0 && belt_moves(gap, -1, m) == 0);

  // The request: Minor Healing Potion 1000 in slot 0 of the full belt, for the player (id 1), as the game's builder
  // makes it (0xED1E0 over the dump, the same bytes).
  Request r;
  r.remove = true;
  r.target_id = 1;
  r.target = kTargetPlayer;
  r.item_id = 1000;
  r.mode = kModeBelt;
  r.page = 0xFF;
  r.x = 0;
  belt_moves(full, 0, r.moves);
  uint8_t out[kRequestSize];
  build_request(out, r);
  const uint8_t want[kRequestSize] = {0x26, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xE8, 0x03,
                                      0x00, 0x00, 0x02, 0xFF, 0x00, 0x00, 0xEC, 0x03, 0x00, 0x00, 0x04, 0x00,
                                      0xF0, 0x03, 0x00, 0x00, 0x08, 0x04, 0xF4, 0x03, 0x00, 0x00, 0x0C, 0x08};
  CHECK(std::memcmp(out, want, kRequestSize) == 0);
  // Kept (Infinite potions): no moves are sent, whatever the moves say.
  r.remove = false;
  build_request(out, r);
  CHECK(out[1] == 0);
  for (int i = 0; i < 3; ++i) {
    uint32_t id = 0;
    std::memcpy(&id, out + 0x12 + i * 6, 4);
    CHECK(id == 0xFFFFFFFF && out[0x12 + i * 6 + 4] == 0 && out[0x12 + i * 6 + 5] == 0);
  }
  // The inventory grid at 3, 1, for the mercenary (id 77): mode 0, page 0, the cell, no moves.
  Request inv;
  inv.remove = true;
  inv.target_id = 77;
  inv.target = kTargetMercenary;
  inv.item_id = 4242;
  inv.mode = kModeStored;
  inv.page = 0;
  inv.x = 3;
  inv.y = 1;
  build_request(out, inv);
  CHECK(out[0] == 0x26 && out[1] == 1 && out[2] == 77 && out[6] == 1 && out[7] == 0xFF && out[0x0E] == 0 &&
        out[0x0F] == 0 && out[0x10] == 3 && out[0x11] == 1 && out[0x0A] == 0x92 && out[0x0B] == 0x10);
  uint32_t first = 0;
  std::memcpy(&first, out + 0x12, 4);
  CHECK(first == 0xFFFFFFFF);
}

// The compiled rows the plugin reads, against the txt.
static void tables(const std::string& dir) {
  constexpr uint32_t kItemsRowSize = 0x1C0;
  std::vector<uint8_t> misc;
  uint32_t misc_count = 0;
  const std::vector<uint8_t> code_file = file(dir + "/itemscode.bin");
  if (!rows_of(dir + "/misc.bin", kItemsRowSize, &misc, &misc_count) || code_file.size() < 0x30) {
    std::printf("misc.bin or itemscode.bin are not at hand - the potion rows were not checked\n");
    ++g_failures;
    return;
  }
  // itemscode.bin: the calc code at its +0x28 (the bytes the rows' calcs point into), its size at +0x2C.
  const uint32_t code_at = at<uint32_t>(code_file, 0x28), code_size = at<uint32_t>(code_file, 0x2C);
  CHECK(static_cast<uint64_t>(code_at) + code_size <= code_file.size());
  const uint8_t* code = code_file.data() + code_at;
  const auto txt = tsv(dir + "/misc.txt");
  const auto states = ids_of(tsv(dir + "/states.txt"), "state");
  const auto stats = ids_of(tsv(dir + "/itemstatcost.txt"), "Stat");
  const auto sounds = ids_of(tsv(dir + "/sounds.txt"), "Sound");
  const auto types = ids_of(tsv(dir + "/itemtypes.txt"), "Code");
  CHECK(!txt.empty() && !states.empty() && !stats.empty() && !sounds.empty() && !types.empty());
  if (txt.empty()) return;
  const auto& h = txt[0];
  const int c_code = column(h, "code"), c_type = column(h, "type"), c_spell = column(h, "pSpell"),
            c_state = column(h, "state"), c_len = column(h, "len"), c_drop = column(h, "dropsound"),
            c_use = column(h, "usesound");
  // The twelve potions of the game; the other rows of the three types (old ones: hpo, mpo, hpf, mpf with pSpell 4 and
  // no stats, the unusable red and blue potions with none) are not of a potion's shape, and the plugin leaves them out.
  static const char* const kPotions[] = {"hp1", "hp2", "hp3", "hp4", "hp5", "mp1", "mp2", "mp3", "mp4", "mp5", "rvs", "rvl"};
  int checked = 0, left_out = 0;
  for (const auto& row : txt) {
    const std::string code4 = cell(row, c_code), type = cell(row, c_type);
    if (type != "hpot" && type != "mpot" && type != "rpot") continue;
    bool potion = false;
    for (const char* p : kPotions) potion = potion || code4 == p;
    // The compiled row of the same code (four characters, space-padded, at +0x80).
    std::string padded = code4;
    padded.resize(4, ' ');
    const uint8_t* r = nullptr;
    for (uint32_t i = 0; i < misc_count && !r; ++i)
      if (std::memcmp(misc.data() + i * kItemsRowSize + 0x80, padded.data(), 4) == 0) r = misc.data() + i * kItemsRowSize;
    CHECK(r != nullptr);
    if (!r) continue;
    if (!potion) {
      int32_t spell = 0;
      int16_t stat1 = 0;
      std::memcpy(&spell, r + 0x94, 4);
      std::memcpy(&stat1, r + 0x9E, 2);
      CHECK(spell != 3 && spell != 5 && stat1 == -1);
      ++left_out;
      continue;
    }
    ++checked;
    int32_t spell = 0;
    int16_t state = 0, type_row = 0, drop = 0, use = 0, st[3] = {};
    uint32_t calcs[3] = {}, len = 0;
    std::memcpy(&spell, r + 0x94, 4);
    std::memcpy(&state, r + 0x98, 2);
    std::memcpy(st, r + 0x9E, 6);
    std::memcpy(calcs, r + 0xA4, 12);
    std::memcpy(&len, r + 0xB0, 4);
    std::memcpy(&type_row, r + 0x12E, 2);
    std::memcpy(&drop, r + 0x134, 2);
    std::memcpy(&use, r + 0x136, 2);
    CHECK(spell == std::atoi(cell(row, c_spell).c_str()));
    CHECK(types.count(type) && type_row == types.at(type));
    CHECK(sounds.count(cell(row, c_drop)) && drop == sounds.at(cell(row, c_drop)));
    CHECK(sounds.count(cell(row, c_use)) && use == sounds.at(cell(row, c_use)));
    const std::string st_name = cell(row, c_state);
    CHECK(st_name.empty() ? state == -1 : (states.count(st_name) && state == states.at(st_name)));
    for (int s = 0; s < 3; ++s) {
      const std::string name = cell(row, column(h, ("stat" + std::to_string(s + 1)).c_str()));
      const std::string calc = cell(row, column(h, ("calc" + std::to_string(s + 1)).c_str()));
      CHECK(name.empty() ? st[s] == -1 : (stats.count(name) && st[s] == stats.at(name)));
      if (!calc.empty()) CHECK(calc_constant(code, code_size, calcs[s]) == std::atoi(calc.c_str()));
    }
    const std::string length = cell(row, c_len);
    CHECK(length.empty() ? len == 0xFFFFFFFF : calc_constant(code, code_size, len) == std::atoi(length.c_str()));
    // What the plugin takes a potion to be: one over time with its stream stat, or a rejuvenation of life and mana.
    if (type == "rpot") CHECK(spell == 5 && st[0] == 6 && st[1] == 8);
    else CHECK(spell == 3 && st[0] == (type == "hpot" ? 74 : 26) && state >= 0);
  }
  CHECK(checked == 12 && left_out == 8);  // five healing, five mana, two rejuvenation potions; eight old rows

  // The classes' potion percents at +0xC8 and +0xCC of their CharStats rows.
  std::vector<uint8_t> chars;
  uint32_t char_count = 0;
  CHECK(rows_of(dir + "/charstats.bin", 0xD0, &chars, &char_count) && char_count == 8);
  const auto ctxt = tsv(dir + "/charstats.txt");
  if (!ctxt.empty()) {
    const int c_class = column(ctxt[0], "class"), c_life = column(ctxt[0], "HealthPotionPercent"),
              c_mana = column(ctxt[0], "ManaPotionPercent");
    uint32_t c = 0;
    for (size_t i = 1; i < ctxt.size() && c < char_count; ++i) {
      if (cell(ctxt[i], c_class).empty() || cell(ctxt[i], c_class) == "Expansion") continue;
      int32_t life = 0, mana = 0;
      std::memcpy(&life, chars.data() + c * 0xD0 + 0xC8, 4);
      std::memcpy(&mana, chars.data() + c * 0xD0 + 0xCC, 4);
      CHECK(life == std::atoi(cell(ctxt[i], c_life).c_str()) && mana == std::atoi(cell(ctxt[i], c_mana).c_str()));
      ++c;
    }
    CHECK(c == 8);
  }

  // The stream stats' shift (ItemStatCost +0x14, ValShift): none for hpregen and manarecovery; life's and mana's 8.
  std::vector<uint8_t> isc;
  uint32_t isc_count = 0;
  CHECK(rows_of(dir + "/itemstatcost.bin", 0x144, &isc, &isc_count) && isc_count > 74);
  if (isc_count > 74) {
    CHECK(isc[74 * 0x144 + 0x14] == 0 && isc[26 * 0x144 + 0x14] == 0);
    CHECK(isc[6 * 0x144 + 0x14] == 8 && isc[8 * 0x144 + 0x14] == 8);
  }
}

int main() {
  rules();
  belt();
  if (const char* dir = std::getenv("D2RCC_EXCEL"); dir && *dir)
    tables(dir);
  else
    std::printf("the game's tables are not at hand (D2RCC_EXCEL) - the potion rows were not checked\n");
  if (g_failures) {
    std::printf("%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("test_potions: ok\n");
  return 0;
}
