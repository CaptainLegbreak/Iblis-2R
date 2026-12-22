
## 2r-m2zg (claude), 2026-12-22 09:54:19Z

# 0x140255D40 notes (2r-m2zg)

Frees a dead unit's stat lists except an item's, permanent ones (flags & 0x181) and those whose state stays in death
(masks at data tables +0x370 players, +0x378 monsters).
candidate.cpp has everything but the mask test. The original computes the word index in rax and the bit number in rcx,
loads the bit into esi, then scales the index into r9 before the unit type picks the table, and tests ecx against esi.
Settled: the check is written out in the loop with `continue` (an inline helper gives `and` for `test`); the tables
pointer as a struct's one member, bit and flags registers then agree.
Open: with the index as a struct member the bit is in esi but the scaled index is not computed ahead; with a plain
index it is, but in rcx, and the bit goes to r9. Tried 54 + 48 combinations of the two and automut to depth 2.
