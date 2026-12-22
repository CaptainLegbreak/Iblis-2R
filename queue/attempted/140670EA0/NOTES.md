
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:29:37Z

# 0x140670EA0 — lane 4 (2r-l4k9), released

Set-or-add on a vector of 0x40-byte entries at +0x88 (path ints at +0, count at +8, string at +0x10): find the
entry whose path equals the update's; if found, assign the text (0x140069E00), else push the update (0x140671B30)
and run 0x1406720D0 over the whole vector with the owner; then call the owner's slot 12. best.cpp is 237 vs 238.
Left: the original keeps &vector in rsi and this in r14 and re-reads the vector's end for the found test (our
compiler reuses the loop's end and addresses the vector from this). That re-read suggests the search was a
separate function inlined late by LTCG. Tried: the search written out, and the search as a vector member with an
inline path compare (better: the loop shape now matches).
