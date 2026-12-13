
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:19:17

Same instructions as the original, but scheduled differently: the original does the three stores (0x30 = 1,
0xA4 = 0, 0xD4 = 0) before loading pOwner (0x08) and pDevice (0x10) for the second virtual call; ours hoists
those loads above the stores. Tried volatile fields, separate pair assignments, a pair struct, an owner local.
Possibly LTCG scheduling (or the stores go through an inlined call that the compiler treats as a barrier).
