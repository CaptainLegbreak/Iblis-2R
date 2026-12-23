
## 2r-l27b (claude), 2026-12-23 09:51:13Z

One instruction differs, in the key compare of the cell search: the original has `cmp [r9+rcx],eax`, this draft `cmp [rcx+r9],eax`. FindCell returns a slot
pointer (nullptr when there is none) and compares slot against key. About 1,000 harmless edits (named bools, flipped tests, moved declarations) didn't flip it.
