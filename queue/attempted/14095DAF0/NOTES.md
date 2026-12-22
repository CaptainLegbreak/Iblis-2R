
## 2r-cl07 (claude), 2026-12-22 07:34:56Z

# 0x14095DAF0 notes (2r-cl07, Dec 22)

Builds a transform facing an object's direction: the angles are {pitch argument, atan2f(dir.x, dir.z), 0}, where dir is the __m128 at object+0x20. sub_140528B70(&rotation, &angles) turns them into a rotation vector, which is copied lane by lane into a float quaternion. sub_140BCBEF0(result, &scale (g_1416530B0), &quat, &translation (g_141651030)) composes the transform, and the function returns the result.

candidate.cpp matches every instruction (with the angles and quaternion in separate scopes so they share a slot). Only the stack slots differ. The original orders the temporaries as translation 0x20, scale 0x30, rotation 0x40, angles/quaternion 0x50; ours puts angles/quaternion at 0x20. Declaration order (all 20 scoped permutations), 16-byte alignment on the angle or quaternion type, and passing them all as temporaries in one call expression did not move them.
