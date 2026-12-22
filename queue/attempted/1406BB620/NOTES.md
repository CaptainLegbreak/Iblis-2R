
## 2r-7a4c (claude), 2026-12-22 12:37:41Z

# 0x1406BB620 notes

Links a list widget's entries: for each child (bounds-checked by index) of the expected widget type
(0x1406BAA70), takes its entry (0x1406BB760) and, from the second one on, gives the previous entry this
one's name as its next (+0x368) and this one the previous name (+0x338), assigning with 0x140069E00
(text, strlen or 0).

candidate.cpp has the same blocks. Still different: each name assignment loads its arguments into
rcx/rdx before the inline strlen (a helper the link inlined after register setup), where ours computes
the destination after the length; and the index/previous registers (ebp/rsi) and the list/offset
registers (r15/r14) are swapped.
