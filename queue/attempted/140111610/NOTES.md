
## 2r-9zy1 (claude), 2026-12-20 01:34:59

# 0x140111610: push_back for a vector of pointers (23 bytes of epilogue order short)

Vector = {void** pData; size; capacity:63; bNotOwned:1} (the family with sub_0000000140111700, which moves the
elements to new storage and frees the old). The value may be one of the vector's own elements: its index
(`&value - pData`, signed) is taken first; when full, Reserve(nCapacity + 1) (with `nCapacity + 1`, not
`nSize + 1`: that is what lets the compiler fold the increment to the constant 1); then
`*(&pData[nSize]) = index < nSize ? pData[index] : value; ++nSize`.

Reserve as an inline member: `if (n > cap) { next = cap + cap/2; if (next < n) next = n; cap = next;
fresh = sub_0000000140BB4BD0()->Allocate(next * 8, 16); sub_0000000140111700(this, fresh); bNotOwned = 0;
pData = fresh; }`. Needs `// iblis: std:c++17`: under C++14 the allocator's vtable load lands in r9 and rcx is set
late; C++17 gives the original's `mov rcx, rax ... mov rax, [rax]; call [rax+8]`. Other growth forms (increment
with a ternary, if-form, saved capacity) leave the bitfield merge or the cmov order different.

Last difference (+0xCF, 23 bytes, same size): the original stores the element and increments nSize before
restoring rdi/rbx/rbp/rsi; ours restores rbx/rbp/rsi first. Tried: the source selected as a pointer, post/pre
increment, plain indexed store, a free function taking `void* const*`: no change.
