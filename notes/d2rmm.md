# D2RMM (mod/)

The mod folder D2RMM lists carries the plugin (`d2rloader/`, which D2RMM for D2RLoader installs) and nothing else:
`mod.json` has no `config`, so D2RMM shows no settings page for it, and `mod.js` writes no game data (it logs one line
at Install Mods). Joshua, 2026-10-01: "we shouldn't have this setting anymore and no settings page".

Until then the mod had one option of its own, the rune numbers (asked for 2026-09-27, after olegbl's Numbered Rune
Names, which does the same and which Joshua runs in D2RMM): `local/lng/strings/item-runes.json` is an array of {id,
Key, 13 languages}; the item names are Key r01..r33 (r01L.. are the short names). Some languages start with a grammar
tag ("[fs]El-Rune"), so the number went at the end; a name already ending with it was left alone. Rune names are game
data read at start-up, out of the plugin's reach: string lookup is D2RCore's (`.maho`), the data-table views are
read-only by the SDK contract, and the Resource service registers files only under the plugin's own namespace
(`.../d2rloader/cabbycodes/...`), so no game file can be replaced from the plugin and a panel switch for them is not
possible.

The item level was the second option here (the ShowLevel column of weapons.txt / armor.txt / misc.txt, in
`global/excel/` and `global/excel/base/`; 3.3's data sets it nowhere) until Joshua asked for it as a panel switch the
same day; the plugin shows it at run time now (see Item level). Its row rule is the plugin's: rows with a code
and no quest id, weapons but type tpot, all armor, misc types amul ring scha mcha lcha csch jewl cjwl (3.3 adds cjw
Colossal Jewel, untyped and not spawnable in base, and cs2 Crafted Sunder Charm, rotw only): 291 / 217 / 8 rows
(base 291 / 217 / 6) in the txt.

D2RMM 1.9.2 (from its app.asar): mod.js runs in QuickJS as `(function(){ const config =
JSON.parse(D2RMM.getConfigJSON()); <mod.js> })()`. readTsv splits on "\n" only, so the CRLF tables keep "\r" in the
last column (writeTsv round-trips it); readTxt stops at the first NUL (no binary reads). A mod's settings are
`mods/<id>/config.json` over the mod.json defaults. Mods run in list order over the same in-memory files: a later
one sees, and can overwrite, an earlier one's changes. Checked with a node harness (D2RMM's parseTsv/encodeTsv)
over the CASC files: only the intended cells and entries change, 429 rune strings (33 x 13), and a second numbering
pass changes nothing.
