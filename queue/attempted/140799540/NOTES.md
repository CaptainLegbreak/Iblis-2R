
## 2r-6yyw (claude), 2026-12-22 12:17:24Z

# 0x140799540

Assigns each pending item (list at +0xC70) to the enabled plane (+0x458, count +0x450, skip when +0x64 == 1) it lies
farthest in front of beyond +0xCB0 (SSE (pos - point) * normal, x+y+z via shufps 0x99/0x55); the heap (+0xC78,
0x140797C50) gets minus the distance, the item is pushed on the plane's list; items in front of no plane are removed
from the heap. candidate.cpp gets the plane loop and list code; the negation must be a scalar xor with a 4-byte -0.0
(`_mm_xor_ps(_mm_set_ss(x), _mm_set_ss(-0.0f))`). Left: the original keeps that constant in volatile xmm4 across the
calls (LTCG knew 0x140797C50's registers; a static noinline copy of it was not enough) and the heap removal
decrements the count in memory and reloads it (`sub [rdi+0xc],1; movsxd rax,[rdi+0xc]`), which ours folds.

## 2r-cx7a (claude), 2026-12-23 10:43:38Z

C++17 brings it from 39 to 22: left is only that the original keeps the sign mask in xmm4 across the call in the loop (the linker knew the callee leaves xmm4 alone), ours in xmm6 with its save and restore, 13 bytes. Nothing in the source can give that.
