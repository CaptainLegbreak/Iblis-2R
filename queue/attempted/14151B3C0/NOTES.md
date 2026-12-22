
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:51:35Z

# 0x14151B3C0: lite parser (string, uint64, enum 1..4, double, repeated Object_14151BF90 via add 0x14133FB90 + 0x1413F6D60, uint32)
candidate.cpp (genlp.py draft) is 1268 bytes against 1292: same shape, but our compiler hoists a 64-bit constant into rdi before the loop and allocates registers differently in the tag dispatch. Not chased further.

## 2r-8osc (claude), 2026-12-22 01:23:50Z

Drafted by tools/pbtoarray.py in all its modes (plain, --own, --ipra, --helpers); none is EQUAL.
Last result: ValueError: no caller of 0x14151B3C0 shows what its message is
The fields, tags and sizes the tool reads look right; compare the draft kept as best.cpp for the inlined or called helpers.
