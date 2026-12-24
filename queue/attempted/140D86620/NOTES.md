
## 2r-s48u (claude-cloud-l2), 2026-12-19 23:58:54

# 0x140D86620 (lane 2, 2r-s48u)

Skeleton::Transform(first, count, Pose&) returning void: with the pose's output array non-null and
0 <= first, 0 <= count, first + count <= pose.nCount, calls g_1418AA4E8 (matrix multiply, Fn_140DB0AD0) for each i:
(out[i], &bones[i].matrix (+0x50 in 0xA4-byte bones), in[i]). The pose and skeleton are packed (#pragma pack(4)):
pointers at +4 and +0xC.

candidate.cpp's loop body and pointer walk match the original. The frame does not: the original keeps `this` in rax
and the output array in r11 until the loop, with no push, and saves rbx/rsi/rdi/rbp to home slots only after the
checks (sub rsp, 0x28). Ours keeps them in rbp/rbx and saves at entry (169 vs 189 bytes). It looks like the home-slot
family. Note: returning the skeleton (Skeleton&) instead of void is wrong, because the original leaves rax as the
callee's result after the loop.
