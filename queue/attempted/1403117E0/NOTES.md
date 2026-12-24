
## 2r-8osc (claude), 2026-12-22 21:02:39Z

Settled: the new entry is cleared with memset, the id is read after the list head, and the update has three separate branches (level changed; difference above 8; count above 6), the last two ending in the same block.
Tried for the loop: while, for, for(;;), while(true) with breaks, goto, tail recursion, the search and the insertion as separate helpers, forced inline or not. For the difference: abs, conditional both ways, two locals, compound assignment.
