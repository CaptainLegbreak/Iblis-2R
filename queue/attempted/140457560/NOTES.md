
## 2r-8hy5 (claude), 2026-12-22 03:36:32Z

# 0x140457560 notes (2r-8hy5)

Picks a target player: the unit's x/y (static path for types 2/4/5, else dynamic path words, 0 without a path),
its level id through UNITS_GetRoom; then over the 8 client slots at game+0x21E0 (slot pointer preloaded, next one
loaded at the end of each pass): same level (inlined GetRoom with its assert), flags +0x124 & 0x10000 clear, alive by
type (player mode not 0/0x11, monster not 0/0xC, else +0x128 & 0x4000000 clear), 0x1403BAF80 distance < 1020,
assert player, then local int[8] class weights {35,40,30,15,0,20,10,25} + (seed LCG roll % 20) > -1 picks it.
candidate.cpp is at 610 bytes once the LTCG dropped arguments are removed. Left: the push-style prologue (ours
`rex push rbx`, original a 1-byte `push rbx`), which shifts everything after it, and the Y switch's compare chain.
Same family as the other push-style prologues.
