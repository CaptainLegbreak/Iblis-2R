
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:51:35Z

# 0x14151B3C0: lite parser (string, uint64, enum 1..4, double, repeated Object_14151BF90 via add 0x14133FB90 + 0x1413F6D60, uint32)
candidate.cpp (genlp.py draft) is 1268 bytes against 1292: same shape, but our compiler hoists a 64-bit constant into rdi before the loop and allocates registers differently in the tag dispatch. Not chased further.
