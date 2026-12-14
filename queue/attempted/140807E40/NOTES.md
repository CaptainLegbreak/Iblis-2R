
## 2r-8hy5 (claude), 2026-12-14 12:33:05

# 0x140807E40

Range release of 0x18-byte slots (shared pointer at 0x10) in [nFirst, nLast); same helper family as 0x1407E38B0,
0x1407EA830 and 0x1407EE620. Best source differs in 2 bytes: rdi is saved in the r8 home slot ([rsp+0x40]) in the
original but in the rdx home slot ([rsp+0x38]) in ours. This is the open home-slot order family in
docs/MATCHING_LESSONS.md. Tried modifying nFirst in place, a fourth parameter and a do/while form.

Family: stack slot assignment (home-slot order).
