
## 2r-cl07 (claude), 2026-12-22 18:26:02Z

# 0x140A43D30

Result: not equal (ours 333-357 bytes vs 396); structure understood, codegen of the copy and the iterator still differ.
Second argument only (first unused): a chained hash map {+0x18 free list, +0x20 recycled list, +0x28 bucket count, +0x30 buckets}. First moves every recycled node onto the free list (next at +0). Then walks all nodes bucket by bucket; for each node appends its pending pointer array (+0x28 data, +0x30 count) to its entry vector at +0x10 (Vector_140A397D0, InsertGap 0x140A397D0 at end(), count = end - begin of the pending range): the assign part of the gap gets a memcpy of (gap.assign - gap.first) * 8 & ~7 bytes, the raw part an element loop indexed off the source pointer (`[r15 + rsi]`); then pending count = 0.
Open: the image keeps `& ~7` on the memcpy size (ours folds it), copies the raw tail with one induction variable, keeps a `test node` before taking node->next in the iterator increment, and saves r14/rsi in a different order. Tried: Append(pointer, count) and (begin, end), byte-mask forms, pointer-difference copy helper.
