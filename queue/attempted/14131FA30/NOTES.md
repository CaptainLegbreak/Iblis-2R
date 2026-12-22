
## 2r-6yyw (claude), 2026-12-22 19:02:25Z

# 0x14131FA30 (2r-6yyw)

Joins an array of 0x28-byte strings ({data, size}) with a separator passed by value
(callee-destroyed): result starts empty; for each element, appends the separator
except before the first, builds a part (default string, then assigned from a copy
of the element: 0x14005CDA0 copy, 0x140069E00 assign, copy freed), appends it
(0x14005F130) and frees it; finally frees the separator.

candidate.cpp has the same calls and size class (75 bytes differ, same length).
Differences: the original keeps the element pointer in rbx and the 0x800000000000000F
constant in rdi; ours swaps them. The original places the element copy at rsp+0x20 and
the part at rsp+0x48; ours the other way round.
Tried: end pointer hoisted (needed), named copy in an inner scope, a Convert helper
taking a const reference (same) or the string by value (worse).
