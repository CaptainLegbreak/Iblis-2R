COPY LOOP SOLVED (the family's old blocker, +0x14 bias): the element is {generated protobuf message (0x28 B: vptr,
_unknown_fields_, _has_bits_[1], _cached_size_ at +0x14, two 8-byte fields), int nStatus at +0x28}. Write the message as
its own struct with protoc 2.6.1's constructors: `SharedCtor()` sets `_cached_size_ = 0`, the fields, then
`::memset(_has_bits_, 0, sizeof(_has_bits_))`; the copy ctor is SharedCtor() + MergeFrom(from). The element has no
constructor of its own (value-initialised by `new (p) Element()`, which gives the +0x28 store first).
Remaining (50 bytes, same length): registers at the function's start: the original loads nSize into rax before moving
the parameters, ours into rdx after; everything else follows from that. Tried: compare orientation, a size local,
Erase(Begin()+n, End()) members, Reserve as an inline member, pLast/pFirst order, four final-loop forms, C++17.
