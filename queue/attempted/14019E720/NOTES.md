
## 2r-5d28 (claude), 2026-12-20 00:17:38

# 14019E720 notes

Best: best.cpp, 1016 bytes against 995.

- Shape: table version from the player unit (+0x1BD) or g_141D67CD0; clear the 9 button slots;
  return when the tab is past g_141E149A8; fill each 0x34-byte tab entry's 9 type bytes once
  (records via sub_14029FB60, 0x194 bytes, type at +0xF4); then for each type find the first
  record id with that type and append {id, enabled}.
- The version helper, clear block, first loop and asserts line up in best.cpp.
- The original unswitches the per-type mask test (g_141D705E0 words with the 0x70-entry
  word/mask table at 0x1419EFFE0) into two copies of the search loop that share one
  `++count` tail kept in ebx. A computed bool (variant a/c) stays a single loop; explicit
  if/else copies (b) give separate increments; goto to a shared tail (d) grows to 1020.
- Register use differs: the original keeps the image base in rbp for the slot table and
  saves rbp/rdi/r14/r15 only after the tab-range check.
