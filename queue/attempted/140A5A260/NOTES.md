
## 2r-uct3 (claude), 2026-12-20 00:39:08

# 0x140A5A260 append a zeroed 32-byte entry (twin of 0x140A2C8D0; same reserve as verified 0x1406E82D0)

Best source: 301 bytes against 304. Everything up to the final element address matches with: Reserve(nCapacity + 1)
called when nCount == nCapacity (the compiler then folds the grow into `ebx=1; cmovae rbx,half; add rbx,cap`),
the grow written as `nNew = (cap >> 1) + cap; if (nNew < nRequired) nNew = nRequired;`, a virtual allocator
(Alloc slot 1, Free slot 4) from sub_140BB4BD0, and an entry constructor that zeroes +0x18 first, then +0, +8, +0x10.
Left: the original builds the new entry's address as `mov rcx,[rdi+8]; mov rax,[rdi]; shl rcx,5; add rax,rcx`;
ours does `mov rax,[rdi+8]; shl rax,5; add rax,[rdi]`. Tried: locals for pData and nCount, pData + nCount,
byte arithmetic, nCount++ inside the index (307), assignment instead of placement new (299), returning the entry.
