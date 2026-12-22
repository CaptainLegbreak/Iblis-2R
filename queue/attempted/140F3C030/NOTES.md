
## 2r-7a4c (claude), 2026-12-22 05:13:06Z

# 140F3C030 (registry constructor with Rehash(0x200))

Read again, not changed (342 vs 360 here). What the original does that ours does not: the temporary table's fields live in callee-saved registers as well as on the stack. During its construction ebx holds the bucket count (0x200, set to 0 on allocation failure), rbp the bucket array and r14d the capacity; after the reinsert loop all four are reloaded from the stack into edi/r14d/rbp/ebx, and the swap writes them back from those registers. Ours keeps the temporary only on the stack and swaps through rcx/rdx/r8d/r9d. A next try: build the temporary from named locals (count, array, capacity) and construct the table from them, so the locals get the registers.
