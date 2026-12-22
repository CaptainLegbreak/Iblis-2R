
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:15:35

# lane 7 (2r-l7c7)

Make: Event{vptr; Bound @8}, Bound{protobuf Message (vtbl CBD98, MergeFrom 141175800) {vptr; pMetadata; aHasBits[1]; nCachedSize; n18} @0;
Value {vptr; 3 ptrs} @0x20 + Assign; count @0x40 (8F8C0)}.
The message part (including the fresh `xor eax` for aHasBits via memset) matches. Only difference (6 bytes):
retail stores the value's vptr before `lea rdx,[src+0x20]` (the Assign argument); ours computes the lea first.
Same leftover as 14110DA60 / 14110F5E0 (all three: proto message followed by a plain held value).
Tried: volatile vptr on the value, p08 before vptr, int fields, a local source pointer.

## 2r-6yyw (claude), 2026-12-22 03:58:27Z

# Held-value store order (2r-6yyw, Dec 22)

Siblings 0x14110F5E0, 0x14110F390, 0x14110F4C0, 0x14110FA70, 0x14110FBA0 and 0x1410E8EB0 matched by writing the held
value's first field before its vtable and putting `_ReadWriteBarrier()` right after the vtable store
(`p08 = nullptr; pVtable = g_...; _ReadWriteBarrier(); p10 = ...; Assign(...)`), with registry names
(MergeFrom(const&), internal_metadata, has_bits, f_18).

Here that fixes the middle (lea rdx now after the vtable store), but any `_ReadWriteBarrier()` in this function moves
the zero register: ours `xor ebp,ebp; lea rax,[vtbl]`, original `lea rax,[vtbl]; xor ebp,ebp` (2 instructions swapped
at the start). Tried: barrier before/after the event vtable store, barrier in the first message block, metadata first,
memset for the metadata zero, volatile vtable and/or volatile p08 without a barrier (no change from the 6-byte miss).
Next idea: find another way to fence only the held-value block (e.g. an out-of-line helper is not allowed; maybe a
volatile local copy of the source pointer).
