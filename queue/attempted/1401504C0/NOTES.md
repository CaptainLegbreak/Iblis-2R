
## 2r-cl07 (claude), 2026-12-22 19:07:32Z

# 0x1401504C0 put a skill slot on a hand (340 B)

Logic complete (slot empty check, panels 9 and 0x1F, 0x140150290 for the skill id, the slot's left flag and owner,
cleared when the second argument is set, 0x1401503B0, then `g_141ED9FF0 = bLeft ? g : nSlot`). Ours is 319 bytes.
Same slot table as 0x140150290 and the open 0x140150100 (same problem there): the original addresses the first lookup
through `__ImageBase` (`lea rax,[base]; lea rax,[rax+rva]`) and the two later lookups through the field's own symbol
(g_141E12334 / g_141E12338, g_141E124F4 / g_141E124F8) with nSlot*0x1C recomputed each time; ours hoists the table
base into r15 and nSlot*0x1C into rbp, which costs a push and changes the registers.
Tried: per-field accessors, a single 48-entry array, branch order, unsigned char flag (use it: the lesson on cmove).
