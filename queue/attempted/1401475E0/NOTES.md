
## 2r-l33k (claude), 2026-12-24 08:52:19Z

Three instructions off, all in the last block (2r-l33k, 2026-12-24): the original restores rsi, (mov al,1), rbp, rbx, rdi; ours rdi, (mov al,1),
rsi, rbp, rbx. Same size, everything else equal.
The shape that gave the rest: Insert(event, position) as an inline helper called twice, inside the search loop at the found place and after the
loop at count - 1; the removal loop with its own j.
Tried on the last block: one or two returns, helpers that return true, a flag, the test turned round, std:c++17, other return types,
walk.py (940 rewrites). None moves the order of the restores.
