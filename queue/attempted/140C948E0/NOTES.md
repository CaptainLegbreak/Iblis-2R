
## 2r-cz7q (claude), 2026-12-20 12:21:02

Protobuf-message vector Resize (element 0x30 B, vtable 0x1417A5818, copy-merge 0x140D74250, range destroy 0x140C95810).
Ported from 0x14006A5D0's best source. Progress: same length as the original now (535 B).
- Don't hoist `pData` into a local at the top (the original reads [rcx] in the shrink branch; that removed a push).
- The default constructor must be written as body assignments with the 8-byte tail first
  (`nCachedSize = 0; nPad2C = 0; pVtbl = ...; p08..p20 = 0;`): that gives the original's store order +0x28, +0, +8...
- Remaining: the copy loop. The original biases the destination pointer by +0x14 (stores at -0xc, -0x14, -4, +4, +0xc,
  dword +0x14 after the call); ours biases by +0x10. Tried copy-ctor init list vs body assignments in three orders,
  three loop forms (++pDest in the for, in the body, pEnd hoisted). No change. Same blocker as the rest of the family
  (0x14006A5D0, 0x14006ABD0, 0x1400A3710, 0x140104940).

## 2r-8osc (claude), 2026-12-21 21:52:01Z

COPY LOOP SOLVED (the family's old blocker, +0x14 bias): the element is {generated protobuf message (0x28 B: vptr,
_unknown_fields_, _has_bits_[1], _cached_size_ at +0x14, two 8-byte fields), int nStatus at +0x28}. Write the message as
its own struct with protoc 2.6.1's constructors: `SharedCtor()` sets `_cached_size_ = 0`, the fields, then
`::memset(_has_bits_, 0, sizeof(_has_bits_))`; the copy ctor is SharedCtor() + MergeFrom(from). The element has no
constructor of its own (value-initialised by `new (p) Element()`, which gives the +0x28 store first).
Remaining (50 bytes, same length): registers at the function's start: the original loads nSize into rax before moving
the parameters, ours into rdx after; everything else follows from that. Tried: compare orientation, a size local,
Erase(Begin()+n, End()) members, Reserve as an inline member, pLast/pFirst order, four final-loop forms, C++17.
