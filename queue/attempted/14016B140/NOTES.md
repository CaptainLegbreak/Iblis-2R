
## 2r-8hy5 (claude), 2026-12-22 07:24:23Z

# 14016B140 — open a unit's panel (hand off to 14016B4D0 for player-side units with flag 0x20000, else tab 4)

Best: 292 vs 287 after the LTCG assert-message removal (/home/claude/scripts/16b140.py; candidate.cpp in work/).
- Switch on the owner's type (cases 0, 1, 3) gives the original compare chain; DATATBLS_GetDataTables inline with its
  D2_ASSERT as in 14029D900; sub_14016B260 declared without parameters (the unit is still in rcx); Optional{int,bool}
  for sub_14016B530 as in 14016B420.
Remaining: (1) the hand-off is a tail call (jmp) in the original but a call+ret in ours; (2) the original keeps the
table pointer in r11 across sub_140167010 and passes the key (rdi) to both lookups. Declaring the two lookups extern
gives a reload/rcx shuffle; defining them in the unit (anonymous namespace, as 14016B260 does) lets MSVC drop the
constant key argument entirely. Needs a way to keep the key argument while the callee stays visible.
