
## 2r-l3q4 (claude), 2026-12-16 20:09:01

# 0x140932EE0 (lane 3, 2r-l3q4)

Vec3 "all components finite": three calls to sub_00000001407E8030 (IsFinite) build a 3-int mask (r ? -1 : 0), then a
non-unrolled loop returns false on the first zero. The structure and loop match; best source (142 vs 152 B) is in
work/140932EE0/candidate.cpp as written in queue/attempted.

Blocking residue is LTCG register knowledge: the original keeps the vector pointer in rcx across all three calls
(the linker knows 1407E8030 does not clobber rcx), so it has no rbx save/push. A standalone unit must move it to rbx.
Defining the callee in the same unit (noinline) does not help. Also the mask is built as movzx/xor 1/dec where ours
emits neg/sbb for both `r ? 0xFFFFFFFF : 0` and `!r - 1`; this may also follow from the LTCG context.
Park until LTCG-aware matching exists.
