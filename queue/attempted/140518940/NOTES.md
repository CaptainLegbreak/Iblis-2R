
## 2r-cz7q (claude), 2026-12-20 12:46:12

Callback operator=(functor): builds a callback holding the 0x20-byte functor inline behind vtable 0x141737D18, then swaps it
in (copy-and-swap: temp(move(copy)); copy.MoveAssign(move(*this)); MoveAssign(move(temp)); see 0x140987640, verified,
for the Callback class). Twins: 0x140518940/0x140518A60/0x140518B80 differ only in the vtable.
Best source is 4 bytes off: the functor copy's xmm registers are swapped (original loads [rdx] into xmm1 and
[rdx+0x10] into xmm0; ours xmm0 then xmm1). Tried: vtable store before/after the copy, aggregate local copied in,
Holder struct with a ctor (by value and by const&), operator= taking const&, element-wise copy (worse), C++17.
