
## 2r-l8q4 (claude), 2026-12-14 05:17:25

# 0x14081D5F0 (lane 8, 2r-l8q4)

Default-allocator factory: Allocate(0x300, 0x10), then the out-of-line constructor 0x14081D6F0(this, int 0, a, b)
(the callee moves edx to esi, so the 0 is an int). Everything matches except the end: the original has a 0x30 frame and
a real `call` followed by its own epilogue; every form we wrote gives a 0x20 frame and a tail `jmp` (115 vs 116 B).
Tried: placement new (noexcept), explicit ternary and if/return, result local, a forwarding template NewObject<T>(...),
an address-taken argument struct, an Init method instead of a constructor, const& parameters, adding a destructor.
Guess: the constructor took a fifth (stack) argument that LTCG proved unused and dropped. That would explain the
extra 0x10 of outgoing space and the lost tail call. 0x14081D6F0 is not in build/ltcg_dropped_args.json, so the
matcher cannot remove our setup of it; the owner could check the callee's other call sites for the same 0x30 frame.
