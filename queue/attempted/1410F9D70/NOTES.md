
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:15:35

# lane 7 (2r-l7c7)

Make: Event{vptr; Bound @8}, Bound{protobuf Message (vtbl CBD98, MergeFrom 141175800) {vptr; pMetadata; aHasBits[1]; nCachedSize; n18} @0;
Value {vptr; 3 ptrs} @0x20 + Assign; count @0x40 (8F8C0)}.
The message part (including the fresh `xor eax` for aHasBits via memset) matches. Only difference (6 bytes):
retail stores the value's vptr before `lea rdx,[src+0x20]` (the Assign argument); ours computes the lea first.
Same leftover as 14110DA60 / 14110F5E0 (all three: proto message followed by a plain held value).
Tried: volatile vptr on the value, p08 before vptr, int fields, a local source pointer.
