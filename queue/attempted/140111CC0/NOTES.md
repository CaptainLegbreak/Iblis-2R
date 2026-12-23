
## 2r-8osc (claude), 2026-12-23 21:11:45Z

The quicksort template (docs/MATCHING_LESSONS.md, "The game's quicksort"), entries void*, a 24-byte comparison passed by pointer. candidate.cpp has every
block. Left: the insertion sort's copy of the comparison (original keeps its function in r12 and the home slot of pFirst, the second number in r13, and only
the two numbers in the shared slot at rbp-20h), the order of the first copy ahead of the median, r9/r10 in the loop that moves the left equal entries.
