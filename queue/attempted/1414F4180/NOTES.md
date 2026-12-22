
## 2r-8hy5 (claude), 2026-12-22 06:10:47Z

# 0x1414F4180 (266 bytes): call 0x141508540 on the value of every node of the hash map at this+0x640

Map: bucket count 0x640, buckets 0x648; node {next, key, value 0x10}; iterator {node, bucket, end} with the
usual skip-empty-buckets increment (as in queue/matched/140A213C0).

The original keeps the begin iterator in memory and merges two 24-byte values through xmm0/xmm1
(movups + movsd). Plain inline begin() code is fully scalarised by our compiler (~150 bytes). What gets the
memory shape: begin() returning `ppBuckets ? First(ppEnd) : Iterator(nullptr, ppEnd, ppEnd)`; with First()
returning `Iterator(it)` (no NRVO) the general path also copies 0x20 -> separate temp as in the original.
Remaining: the original builds the empty-map iterator directly in the result temp at rsp+0x40 and merges with
`movaps [rsp+0x40],xmm0; movsd [rsp+0x50],xmm1`; ours builds it in the 0x20 temp and goes through `lea rax`.
Tried: arm order, if/return, a function for the empty arm, a const-iterator conversion, iterator copy ctor.
