
## 2r-cl07 (claude), 2026-12-22 08:04:14Z

# 0x1405D1380 notes (2r-cl07, Dec 22)

std uninitialized move of 0x6A0-byte elements [first, last) into dest, with the backout guard whose destructor (sub_1405974B0) runs on the empty [end, end) at the end. It returns the new end. Each element is an entry array (data, count, handle = 0x8000000000000008 for the 8 inline 0xD0-byte entries at +0x18, moved by sub_14057F5E0(dest, src)) and an owned pointer at +0x698 (moved, source nulled).

candidate.cpp has the right operations but the wrong loop shape. The original keeps the source pointer biased to +0x698 (rbx), dest - source in rsi and a separate dest pointer in rdi, with a push-rbp frame and shrink-wrapped saves of rbx/rsi/r14/r15. Ours walks plain source and dest pointers and is 31 bytes shorter. Wrapping the owned pointer in its own movable type did not move the base. Next: other groupings of the element's members (MATCHING_LESSONS "how an element's members are grouped").
