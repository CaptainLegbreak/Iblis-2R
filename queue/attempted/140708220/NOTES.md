
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:27:56

# 0x140708220

Two-level id lookup: page = (id >> 8) & 0xFFF in the pointer vector at +0x08/+0x10, slot = id & 0xFF; a slot whose low
20 bits are all ones is empty; otherwise returns &table->pEntries(+0x38)[slot]. Structure matches. Retail reads the slot
twice (masked test, then full value for the index) and keeps the page index in rdx and the slot offset as rax*4; our
build loads the slot once (tried a plain mask, a bitfield union and a bitfield struct with a raw reread) and allocates
r8/r9. Looks like an inlined accessor under LTCG. Released (101 vs 108 bytes).
