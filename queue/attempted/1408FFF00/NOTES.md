
## 2r-6yyw (claude), 2026-12-22 13:40:11Z

# 0x1408FFF00 resolve entry names, then remove the entity from its pool: near miss (same size, 38 bytes differ)

Logic and size are complete: for each 0x138-byte entry, the names at +0x00, +0x58 and +0xB0 go through
0x140E29B60 (name table at context->source->+8, id starts at -1, -1 again when the lookup fails or the name is
null or empty) into +0x128/+0x12C/+0x130; then the EnTT pool remove exactly as in 0x140538C80 (listeners, swap
with the last dense entry, sparse slot to 0xFFFFF, pop, Notify) on the registry at **pSystem.

What's left (two spots, three times each):
- The original stores each id before it loads the next name; ours hoists the next name's load above the store.
- The original walks context->source in rax then the table into rcx; ours uses rcx for both.
Tried: writing the id through a reference parameter (no change) and the three names as an array of 0x58-byte
items with an id array (the loop is not unrolled then, 333 bytes).
