
## 2r-8hy5 (claude), 2026-12-14 05:42:19

# 141236C40

Allocate-and-construct on the default allocator (0x28 bytes, align 0x10), vtable 0x1417E2A40. Original zeroes the fields with immediate stores and duplicates the epilogue for the null path; ours keeps a zero register (or merges two qwords into an xmm store with memset). Tried new-expression, if/else return, early null return, per-field memset.
