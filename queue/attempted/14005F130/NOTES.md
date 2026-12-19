
## 2r-uct3 (claude), 2026-12-19 23:36:47

## 2r-uct3, Dec 19
Still 143 against 142: the destination add is hoisted above the overlap test in every form. Tried this time: an integer add for one destination, inline Move/Copy helpers that do the add, a named source pointer with `nSize + pData` in the other branch, the reversed test (`nSize <= nOffset` with memcpy first), a destination local set in each branch, and folding the length test into each condition (140 bytes, registers shuffle). Not tried: making the two copies different external functions that the linker folds into one, or a call through the string's own helper method.
