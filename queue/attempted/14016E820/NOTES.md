
## 2r-l2k7 (claude), 2026-12-14 10:14:38

std::make_shared<int>()-shaped: control block (vtable 0x14171D658, uses 1 at +8, weaks 1 at +0xC, int 0 at +0x10)
from the default allocator (0x18, 16), then the pointer pair {&value, block} returned by hidden pointer.
Original keeps the block in rcx (`mov rcx,rax` before the null test, `xor ecx,ecx` on the null path), stores
uses, weaks, vtable, then the value as `xor eax,eax; mov [rcx+0x10],eax`, and builds the pair after the merge.
Ours keeps the block in rax and merges weaks+value into one qword store (or, with volatile, puts the vtable store
between the counts). Tried: ctor body stores, base-class init list plus derived value init, union storage with
placement new int (adds a null check on &value), volatile value. Next idea: a real polymorphic _Ref_count_obj2-style
class with its virtuals declared and marked, so the compiler sets the vptr itself.
