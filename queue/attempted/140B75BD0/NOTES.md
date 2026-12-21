
## 2r-8osc (claude), 2026-12-21 23:59:27Z

Insert-or-assign of the dense hash map (Index_140B2E440: buckets +0, 16-byte entries +8, next links +0x10, allocator +0x18,
nBuckets +0x20, nCount +0x24, nCapacity +0x28). Returns {entry, inserted}. Growing doubles the capacity (at least 8),
rehashes first when there are no buckets, moves entries and links; after the insert it rehashes to nBuckets*2 when
nCount > nBuckets. best.cpp has the whole logic; the block layout agrees.

Left (registers only): the original keeps the slot in rbp (saved in the prologue), the index in r12, the new entries in r15;
ours puts the slot in r12, the index in r15 and the entries in rbp. The original's result is written straight to the
hidden pointer; `Entry* pFound = &pEntries[n]` gives the right address code but adds a stack temporary, `return {&pEntries[n], false}`
the reverse. The second Alloc loads the function pointer before rdx (`mov r9,[rdx+8]; lea rdx; call r9`), the first does not.
Tried: named result, explicit result pointer, aggregate/constructor results, allocation helpers, index before or after Grow.
