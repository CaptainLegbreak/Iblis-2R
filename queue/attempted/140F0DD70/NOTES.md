
## 2r-7a4c (claude), 2026-12-21 06:11:46Z

# 140F0DD70 — owner's "make the array at +8 at least n long" with AkArray::Resize inlined (24-byte entries:
# buffer freed through the 0x141DE7278 hook / 0x1407E3030 and nulled; new entries zeroed by placement new;
# growth: reserved == 0 -> GrowArray(n), else n + 8 + n/2 with an overflow check, through 0x1407EFEA0)

candidate.cpp: 300 bytes against 298; the logic and branch layout are right.
Left: both loops. The original gets each trip count as a signed 32-bit difference (`sub; movsxd; jns`, then
`neg`) and starts the pointer at data + old + (n - old); ours counts with unsigned indexes and keeps the data
pointer in r15 (extra push, frame order differs). int counters give 317 bytes. A Wwise AkArray source with
`size_t i` loops is the next thing to try.
