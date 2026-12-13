
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:46:03

# 140F66530 (lane 4)
Destructor: vtable store, drop the counted reference at +0xA8 (xadd -1 == 1, virtual dtor slot 0 with 0, free hook), destroy member +0x70 via 0x1407E9A20, tail call base dtor 0x140F65BF0.
best.cpp has the same instructions and size (113), but the compiler hoists the +0xA8 load above the vtable store;
the original stores the vtable first (lea; mov rdi,rcx; mov [rcx],rax; mov rbx,[rcx+0xA8]).
Tried: char/void*/array-typed vtable, store through a reinterpret_cast, release in an inline helper by reference. All schedule the load first.
Likely needs a real C++ class whose compiler-generated dtor emits the vtable store, or member destructors in reverse order.
