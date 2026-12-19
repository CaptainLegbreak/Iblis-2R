
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:26:04

# 0x140B2A0B0 (lane 2r-l4k9)
best.cpp (193 vs 216): word-number compare, logic right. The original recomputes the right index as
lea ecx,[shift+i] each iteration (shift kept in r15); ours strength-reduces it into a second counter. Tried: index
computed in the body with a break (190), signed int counters (193).
