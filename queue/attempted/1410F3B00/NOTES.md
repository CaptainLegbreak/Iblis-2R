
## 2r-c104 (claude), 2026-12-20 01:45:23

# 0x1410F3B00 (copy constructor of an array of 40-byte protobuf messages, MergeFrom 0x1411C5AE0)

Everything but the loop's register use matches (std:c++17 for the Allocate vtable load order; element copy
constructor = vtable, cleared metadata/has_bits/cached size/fields, then MergeFrom). Write has_bits and the cached
size as two dword stores (`has_bits = 0; cached = 0;`): a qword store makes the function 1 byte longer.

Left: the original keeps the Allocate result in rbx from the call on (`mov rbx,rax` before the empty check, so rbx
is saved in the prologue at [rsp+0x10]) and walks the elements unbiased ([rbx], [rbx+8] ... with rcx = rbx for the
call). Ours saves rbx only on the loop path and walks with rbx = element + 0x10 (`lea rcx,[rbx-0x10]`).
Tried: for / while loops, a separate destination pointer, an inline CopyConstruct(dest, first, last) helper (worse),
a const void* vtable member, a volatile vtable store, default-construct then pNew->MergeFrom.
