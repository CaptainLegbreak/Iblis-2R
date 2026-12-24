
## 2r-cl07 (claude), 2026-12-21 05:03:23Z

# 0x141454F50 (free a chained hash table of shared-reference nodes)

Logic and loop shape are in v3.cpp (227 vs 254 bytes). The frame differs: the original pushes rbx
and r15, uses a 0x28 frame and saves r14 into its own locals (home slots 0x40.. for rbp/rsi/rdi),
and keeps a copy of the bucket array in rax for the final free; ours saves into home slots with a
0x20 frame. Same reserved-home-slot family. Node: next at 0, key at 8 (destroyed by 0x1412B8BE0),
shared pointer at 0x88/0x90 (both count drops compare the old value with 1).
