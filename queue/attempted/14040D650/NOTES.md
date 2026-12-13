
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:32:16

# 0x14040D650 (2r-l7c7)
Record 12 (skip if state 0 or 1): quest 11 nInitNo 2/3 -> states 2/3; nInitNo 4 with nState 2-3 -> state 4, nState 4 -> state 5.
candidate.cpp is byte-identical except the state-5 store: retail does `or byte ptr [rdx+0x18],0x20` (memory),
ours reuses the byte already in cl (`or cl,0x20; mov [rdx+0x18],cl`), 2 bytes longer (220 vs 218 after the dropped arg).
Tried: if/else chain, early returns, combined conditions, nested switch, a shift-based set and a computed state
number for state 5. All keep the cl reuse. Probably a PGO/LTCG difference on that cold path.
