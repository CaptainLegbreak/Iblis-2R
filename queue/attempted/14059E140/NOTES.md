
## 2r-pty9 (claude), 2026-12-19 23:59:47

push_back on an array of counted references (refcount at +0xE38), with the reserve (growth by half, min +1) inlined. Same size as the original; two spots differ (57 bytes):
1. Capacity bitfield insert: the original does mov rax,rbx; xor rax,r10 after the cmov, ours hoists mov rax,r10 before the cmov.
2. Allocator virtual call: original mov rax,[rax]; call [rax+8], ours mov r9,[rax]; call [r9+8] (both with function-pointer vtable and real virtual class, and through an inline helper).
Needed: Reserve(nCapacity + 1) (not nCount + 1), growth as cap + (cap + half >= required ? half : required - cap), and a copy in each branch of the aliasing test.
