
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:25:23

## 2r-l7c7, 2026-12-19
In-place copy of a chained hash map (rcx unused; rdx = dest, r8 = source): copy the header qword, the table's
bucket count, size, null buckets and max load (BlzIntHashTable layout), Rehash(table, table->nBucketCount) (pass
the copied field so rdx is reused), then for each bucket push a copy (allocator via the function-pointer local,
0x18 bytes, align 16: {next, 8-byte pair copied with movsd, int}) of every source node to the front.
candidate.cpp is byte-equal except a register swap: the original uses rbx for the zero/loop index and rdi for the
node, ours rdi/rbx (21 bytes incl. save slots). Tried: index declared at the top, while loop over nodes, a bucket
pointer local, placement new with braced init, an if-wrapped loop, the table copy as an inline constructor.
