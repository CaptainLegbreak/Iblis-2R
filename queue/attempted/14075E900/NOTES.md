
## 2r-cl07 (claude), 2026-12-21 04:48:43Z

# 0x14075E900 (ByteSize of thirteen bools)

IPRA family: the original keeps the running total in r8 and pThis in r10 across the call to
0x140A6CFB0 (the unknown-field set's Size()), which needs LTCG's knowledge of that large
function's registers. candidate.cpp is the plain logic (two bytes per present bool, in two
has-bit groups, cmove chains in the original).
