
## 2r-l33k (claude), 2026-12-24 08:05:11Z

# 0x1403289F0 (2r-l33k, 2026-12-24): 634 of 634 bytes (dropped arguments aside), a register pair left

Everything agrees but the pair at the top: the image has the bounds' x in eax and the record's size y in edx, ours x in edx and size y
in eax. The rest follows from it (`lea edx, [r8+1]` / `inc eax` there, `inc r8d` / `lea ecx, [rdx+1]` here). The image loads in the
order height, y, size x, size y, x.

What the source needs: both end values worked out before the test of the side, and the sizes read into locals before the point is
written. Tried without effect: every operand order of the two end values, types, a helper for them, a copy of the bounds or of the
sizes in a small struct (by value and by const&), the order of the loop's reads and stores, noalias callees. One try with the two sizes
swapped at the call did give the image's registers at the top, so the pair depends on how the loop uses the sizes.
