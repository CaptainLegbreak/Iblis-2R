
## 2r-8hy5 (claude), 2026-12-14 17:08:33

# 0x1409BCF30
RSSetShadingRate wrapper: base = sub_1409AD990(rate); if combiners given, map each of 2 bytes (0..3 kept, else 4)
into an int array in the r8 home slot; call command list vtable +0x268 (at this+0x88). The original keeps `this`
in r11 across the call to sub_1409AD990 (LTCG knows the callee leaves it), saving only rbx; a normal compile needs a
second callee-saved register (154 vs 138). LTCG volatile-across-call family.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:01:56Z

# 0x1409BCF30 (lane 4, 2r-l4k9)

Confirmed 2r-cl08's result: with 0x1409AD990's verified body in the unit, `this` stays in r11 and the frame matches;
137 vs 138 bytes. Two differences are left, both in the combiner loop:
- The game counts up (edx from the zero register, `inc edx; cmp edx, 2; jb`); ours always becomes a count-down
  (`lea r9d,[r10+2] ... sub r9,1; jne`).
- The game's array is in r8's home slot (rsp+40h); ours is in rcx's home slot (rsp+30h).
Tried without change: array in the inner scope, do-while, while, `!= 2`, separate source pointer, split body,
sizeof bound, unsigned index into both arrays. A 64-bit index unrolls (129 B). The up-count suggests the trip count
was only known to be 2 after LTCG/PGO (for example a count from another unit).
