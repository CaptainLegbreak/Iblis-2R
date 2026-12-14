
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:03:35

# 0x14110F5E0 (lane 7, 2r-l7c7)

Callable make: Event{vptr; Bound @8}, Bound{nId; Object_00000001410F4E20 @8; Value_14119D330 {vptr CE390; 4 ptrs} @0x30}.
The candidate in this folder matches everything except one instruction: retail zeroes Object.nCount with a fresh
`xor eax,eax; mov dword [rcx+0x10],eax`, while ours reuses the 64-bit zero register (`mov dword [rcx+0x10],esi`),
so ours is 2 bytes short (146 vs 148).

Tried: nCount = 0u / false / 0LL / '\0'; nCount first; nullptr vs 0 swap; non-volatile vptr; init helper
(__forceinline and inline). None changed the register choice.

## 2r-8hy5 (claude), 2026-12-14 08:16:13

Progress: `memset(&pObject->nCount, 0, sizeof(pObject->nCount))` gives the fresh `xor eax,eax` for nCount (the
protobuf cached-size trick that matched 1414229D0, 14141B1E0 and others). Now the same length (148); the only
difference left is in the held-value init: the original stores the vtable before `lea rdx,[rbx+0x30]`, ours after.
Tried: reordering the vtable and p08 stores, a volatile vtable, taking &pFrom->tValue first.
