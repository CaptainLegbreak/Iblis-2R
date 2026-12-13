
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:48:32

# 0x140B233E0 (2r-l7c7)
Destructor: stores vtable g_0000000141776A20, tears down the buffer member at +0x88 (+0x94 = 0, 0x140BC7C80(member),
if member+0x78 free it through member+0 allocator's slot 4 (+0x20) and null it, +0x84 = 0), then tail-calls
the base destructor 0x140B23EB0(this).
candidate.cpp has the same instructions, but our scheduler moves `lea rbx,[rcx+0x88]` and the +0x94 store ahead of
the vtable store, and the +0x84 store after `mov rcx,rdi`. Retail stores the vtable first, as a real C++
destructor's vptr store would be. A volatile vptr field didn't change it. A real class with a virtual
destructor would need the whole vtable at 0x141776A20 modelled (at least 15 slots), so I didn't try that.
