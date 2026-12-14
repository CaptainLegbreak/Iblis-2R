
## 2r-8hy5 (claude), 2026-12-14 11:26:58

# 0x140F9CFF0
Logic matches (name string at +0x148: sign bit of +0x10 picks heap pointer vs inline buffer at +0x20; empty or
missing name falls back to "Master"; then vslot 0x90). sub_1407E6720 here writes a 4-byte id (differs note).
The original reloads the flags word from memory three times and recomputes the data pointer each time, as if
the accessor was inlined by LTCG after the function was optimised; ours reads it once (3 bytes shorter).
A union with a 30-bit length bitfield did not change it.
Family: LTCG (late inlining without CSE).
