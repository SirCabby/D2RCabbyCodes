// The presets file: format a list, read it back, and survive what a hand edit might do to it. And the most points a
// skill takes (src/character.h), as the server's handler reads it: when the game's tables are at hand (D2RCC_EXCEL =
// the loader's compiled excel folder, where its txt copies lie too), every compiled Skills row's maxlvl against
// skills.txt.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "character.h"
#include "presets.h"

using namespace d2rcc::presets;
namespace character = d2rcc::character;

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

// The rows of a compiled table (a D2RLBIN file has one or more tables: the one with rows of this size).
static bool rows_of(const std::string& path, uint32_t row_size, std::vector<uint8_t>* rows, uint32_t* count) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return false;
  const std::vector<uint8_t> d((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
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
    if (!line.empty() && line.back() == '\t') cells.emplace_back();
    out.push_back(cells);
  }
  return out;
}

static int column(const std::vector<std::string>& header, const char* name) {
  for (size_t i = 0; i < header.size(); ++i)
    if (header[i] == name) return static_cast<int>(i);
  return -1;
}

// The most points a skill takes: the row's maxlvl, 20 where it has none, as the handler has it; and over the game's
// tables, the compiled rows' maxlvl where the handler reads it, against the txt.
static void check_most_points() {
  CHECK(character::most_points(20) == 20 && character::most_points(1) == 1 && character::most_points(99) == 99);
  CHECK(character::most_points(0) == character::kDefaultMaxPoints && character::most_points(-1) == 20);
  const char* dir = std::getenv("D2RCC_EXCEL");
  std::vector<uint8_t> skills;
  uint32_t count = 0;
  if (!dir || !*dir || !rows_of(std::string(dir) + "/skills.bin", character::kSkillsRowSize, &skills, &count)) {
    std::printf("the game's tables are not at hand (D2RCC_EXCEL) - its Skills rows' maxlvl was not checked\n");
    return;
  }
  const auto txt = tsv(std::string(dir) + "/skills.txt");
  const int id_col = txt.empty() ? -1 : column(txt[0], "*Id");
  const int max_col = txt.empty() ? -1 : column(txt[0], "maxlvl");
  CHECK(id_col >= 0 && max_col >= 0);
  if (id_col < 0 || max_col < 0) return;
  int rows = 0, capped = 0, uncapped = 0;
  for (size_t r = 1; r < txt.size(); ++r) {
    const auto& row = txt[r];
    if (static_cast<int>(row.size()) <= id_col || row[id_col].empty()) continue;
    const int id = std::atoi(row[id_col].c_str());
    CHECK(id >= 0 && static_cast<uint32_t>(id) < count);
    if (id < 0 || static_cast<uint32_t>(id) >= count) continue;
    const size_t base = static_cast<size_t>(id) * character::kSkillsRowSize;
    const int txt_max = static_cast<int>(row.size()) > max_col ? std::atoi(row[max_col].c_str()) : 0;
    CHECK(at<uint16_t>(skills, base) == id);
    CHECK(at<int16_t>(skills, base + character::kSkillsMaxLevel) == txt_max);
    ++rows;
    if (txt_max > 0) ++capped;
    else ++uncapped;
  }
  CHECK(rows > 0 && capped > 0);
  std::printf("the game's Skills rows: %d, %d with a maxlvl, %d taking the handler's 20\n", rows, capped, uncapped);
}

int main() {
  check_most_points();
  Preset a;
  a.name = "Blizzard \"cold\" \\ sorc";
  a.char_class = 1;
  a.level = 85;
  a.strength = 60;
  a.dexterity = 25;
  a.vitality = 400;
  a.energy = 35;
  a.skills = {{36, 1}, {37, 1}, {39, 20}, {59, 20}};
  Preset b;
  b.name = "Hammerdin";
  b.char_class = 3;
  b.level = 90;
  b.strength = 150;
  b.dexterity = 75;
  b.vitality = 350;
  b.energy = 15;
  b.skills = {{112, 20}, {113, 20}};

  const std::string text = format({a, b});
  CHECK(text.find("[[preset]]\nname = \"Blizzard \\\"cold\\\" \\\\ sorc\"\nclass = 1\n") != std::string::npos);
  CHECK(text.find("skills = \"36:1 37:1 39:20 59:20\"\n") != std::string::npos);

  const std::vector<Preset> back = parse(text);
  CHECK(back.size() == 2);
  if (back.size() == 2) {
    CHECK(back[0].name == a.name && back[0].char_class == 1 && back[0].level == 85);
    CHECK(back[0].strength == 60 && back[0].dexterity == 25 && back[0].vitality == 400 && back[0].energy == 35);
    CHECK(back[0].skills.size() == 4 && back[0].skills[2].id == 39 && back[0].skills[2].points == 20);
    CHECK(skill_points(back[0]) == 42);
    CHECK(back[1].name == "Hammerdin" && back[1].char_class == 3 && back[1].skills.size() == 2);
  }

  // Hand edits: CRLF, comments, a nameless preset, bad skill pairs, another table.
  const std::vector<Preset> edited = parse(
      "# note\r\n[[preset]]\r\nname = \"  Trapsin  \"  # comment\r\nclass = 6\r\n"
      "skills = \"251:20 x 252 253:0 254:300 255:5\"\r\n"
      "[[preset]]\r\nclass = 2\r\n"
      "[other]\r\nname = \"not a preset\"\r\n");
  CHECK(edited.size() == 1);
  if (edited.size() == 1) {
    CHECK(edited[0].name == "Trapsin" && edited[0].char_class == 6);
    CHECK(edited[0].skills.size() == 2 && edited[0].skills[0].id == 251 && edited[0].skills[1].id == 255);
  }
  CHECK(parse("").empty());
  CHECK(parse("[[preset]]\nname = \"no class\"\n").empty());

  // Names: control characters go, spaces are trimmed, long names are cut on a character boundary.
  CHECK(clean_name("  a\tb\n ") == "ab");
  const std::string longname = std::string(47, 'x') + "\xC3\xA9" + "yyy";  // an e-acute across the limit
  CHECK(clean_name(longname) == std::string(47, 'x'));
  CHECK(std::strcmp(class_name(7), "Warlock") == 0 && std::strcmp(class_name(9), "Unknown class") == 0);

  if (g_failures) {
    std::printf("%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("test_presets: ok\n");
  return 0;
}
