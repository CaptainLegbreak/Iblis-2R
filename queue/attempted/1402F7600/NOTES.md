
## 2r-l38k (claude), 2026-12-24 03:23:32Z

# 0x1402F7600 DRLGOUTPLACE_InitLevelLinks (D2R form of Codex 1.14d OutPlace.cpp), 1640 B

candidate.cpp (climb.py's best, with `// iblis: std:c++17`) leaves one spot: the first loop's data-tables lookup.
The image hoists the slot address (`mov r11d, edi; shl r11, 4; add r11, table`) and keeps the version check
(`lea eax,[rdi-1]; cmp al,2`) inside the loop. With `D2DataTables* const& pTables = g_aDataTables[v].tables`
(what gets every register right) ours indexes the table inside the loop; with a plain pointer it hoists both the
address and the check, and the register choice of the whole function changes. Slot references, a separate
GetDataTables inline and moving the assert didn't help.
D2R facts it uses (checked against the disassembly):
- Arguments: (version, drlg, link table, pfLink, pfFlag); called by 0x1402F9990 with the act link tables.
- Link entries are 0x18 bytes: linker function (takes version and the link data) +0, level +8, link +0xC, link ex
  +0x10. The link data is 0x1F8 bytes: seed, 15 coords +8, link table +0xF8, nRand[4][15] +0x100, iteration +0x1F0,
  current level +0x1F4; `= {}` gives the image's two memsets around the table pointer.
- The -1 fill must be four separate loops (one per nRand row, order 2, 3, 0, 1) to be vectorised as in the image.
- The first loop walks the links by pointer with a separate counter; the level def lookup checks 0 <= id < count.
- Black Marsh (6) sets Outer Cloister's (27) direction from the drlg seed: `(roll & 1) ? 1 : 2` and `~roll & 1`, no
  unsigned char casts; pfFlag gets (level, counter, nRand[0]); warps go through 0x140259460 and the inlined
  DRLG_SetWarpId of 0x1402F7C70, skipped when drlg+0x870 (act) is 4.
