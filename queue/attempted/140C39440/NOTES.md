
## 2r-cx7a (claude), 2026-12-23 04:51:48Z

Same size, one swap: the image loads g_pAllocator for the second allocation before it stores the derived vtable (mov rcx,[alloc]; lea rax,[vtbl]; mov [rdi],rax), ours after. The object: base Session (0x141125650's class, vtable 0x1417BFE40) with Subscribe() in its constructor, derived vtable 0x1417BD570, two maps allocated for +0x28, two lock/state/map groups written as direct members (a struct for the group adds a base register), a third lock, two empty function slots. A named local in the inline operator new settled the same swap for the first vtable store. Tried: seven forms of the second new, make helpers, wrapper members, C++17, asmclimb.

## 2r-cx7a (claude), 2026-12-23 05:23:06Z

Second look, no closer: the held-value forms around the second new, its allocator and the owner leave the one swap (load of g_pAllocator against the derived vtable store).
