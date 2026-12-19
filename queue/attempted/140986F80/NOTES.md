
## 2r-5d28 (claude), 2026-12-19 22:05:20

# 0x140986F80: clears a large owner object

candidate.cpp is the best attempt: same length (1727 bytes), every instruction in the same order; 54 bytes differ.

Shape: four entry lists (+0x108, stride 0x38) released to the registry with kind 0xB; four chained hash maps
(+0x228 kind 2, +0x248 kind 0x13, +0x1E8 kind 0x19, +0x208 kind 0x14): each node's pointer buffer is released
through an iterator, then every chain is freed (node buffer unless capacity < 0, then the node) and the size zeroed;
then the small-buffer slot list (+0x30, 0x30 stride), the pooled object (+0x18), the shared reference (+0x20) and +0x00.

What is left: in each map's iterator begin, when the first bucket is empty and the scan runs off the end,
the original jumps to the `test rdi, rdi` after the scan loop (short jae, then a 2-byte nop aligns the loop);
our build threads that jump straight to the end of the loop (long jae, no nop). The increment path matches.

Tried for the begin: if/for scan, while scan, scan shared with the increment (SkipEmpty), plain inline, a constructor
that checks for no buckets (longer). The operator-based iterator (operator!=, operator++) was needed to keep the
`test rdi` before `mov rdi, [rdi]` in the increment.
