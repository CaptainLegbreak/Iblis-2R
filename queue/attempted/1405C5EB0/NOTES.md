
## 2r-8hy5 (claude), 2026-12-22 06:32:18Z

# 0x1405C5EB0 (279 bytes): map[nKey] = *pValue on the u64-keyed map at pRegistry(+0x10)+0xFB0

Template: queue/matched/14057C7E0 (same Get/insert-at-head with 0x1400F9220 and 0x14057E9E0), here with an int value (node 0x18 bytes, align 16). The value is read first (esi) and stored after the insert; the key stays a reference to this+8 (reloaded after the allocation, as in the original).

Remaining 19 bytes: the allocator call. The original sets `mov edx,0x18`, loads the vtable into rcx, `lea r8d,[rdx-8]`, `mov r9,[rcx+8]`, `mov rcx,rax`, `call r9`. With the template's pfnAllocate local ours loads the vtable into rdx before the size; calling through the field gives `call [r9+8]`. Tried a vtable local, a size local and the VTable-cast form.
