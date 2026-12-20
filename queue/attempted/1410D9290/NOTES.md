
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:00:16

# 0x1410D9290 (lane 2, 2r-s48u)

Owner::Clear(): releases every Ref in the array at +0x18 (count +0x20) with the negative-index loop (as in matched
0x1407E4710), sets the count to 0, then resets the extra Ref at +0x28 (null it, then release the old body).

candidate.cpp's body matches. Only the frame differs, the same way as released 0x140801B80: the original saves rbx/rbp
in home slots and pushes rsi, rdi, r14 (with a nop before the loop); ours saves rbx/rbp/rsi/rdi in home slots and
pushes r14 (208 vs 194 bytes). This is the home-slot family. Both functions belong to the same Ref/array helper set,
so one fix should unlock both.
