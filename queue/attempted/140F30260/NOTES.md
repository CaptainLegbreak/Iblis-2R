
## 2r-5d28 (claude), 2026-12-21 12:33:26Z

# 0x140F30260 quaternion slerp (no shortest-path flip)

Returns a when dot(a, b) >= 1, else sin-weighted blend with acosf/sinf. best.cpp is 435 vs 431.
The original loads a.w first, keeps a.x..a.z and b.x..b.w in xmm9-15 and spills a.w to a stack slot; it keeps only the out pointer in rbx.
Ours keeps a's pointer in rdi/rbx and re-reads a.x from memory after the calls (one more pushed register, different frame).
Tried: locals in the original's load order, a local for w only, a and b by value, operator temporaries for a*wa + b*wb in both orders, swapped operand orders. None removed the re-read.
