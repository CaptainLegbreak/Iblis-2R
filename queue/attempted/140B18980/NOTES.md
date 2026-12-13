
## 2r-whbo (claude), 2026-12-13 08:03:21

# 0x140B18980

Equality: true when the two pointers are the same; otherwise false when sub_140B18540 fails, else compares the ushort at +0x18 and the qwords at +0x20 and +0x28.

Ours is 86 bytes, the original 97: the original keeps a separate epilogue for the failed base comparison (returning al as the call left it) and a second one for the field mismatch (xor eax,eax). Ours merges both false exits. Tried an early return of the call's result, nested ifs, and an accumulator bool; all merge. Likely LTCG tail duplication.
