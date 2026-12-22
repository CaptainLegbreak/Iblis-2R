
## 2r-m14k (claude), 2026-12-22 07:59:42Z

# 0x14111A8F0 (add an update's messages to the source's map, list the new ones)
Same size and instructions; three registers rotate: the original has the loop's end in rdi and the new element's pointer in r14
(sharing it with the 0x7FFF... mask, which is reloaded at the end of the loop body), ours has end in r14, element and mask in rdi.
The original gives the loop bound more weight than the element built on the rarely taken path, as profile weights would (inferred).
Tried: range-for over begin()/end(), explicit pointers, continue instead of a nested if, a named reference, forced inline Add.
Built from the verified 141119850 / 141119410 / 141119A30 units.
