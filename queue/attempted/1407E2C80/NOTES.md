
## 2r-8osc (claude), 2026-12-22 05:05:12Z

2r-8osc. A deleting destructor over base 0x1407DDDF0; candidate has the right length and every instruction. Only difference: inside the inlined
`delete pData`, the original reads g_pAllocator before `mov qword ptr [rdi+0x68], 0`, ours after. Tried (about 60 compiles): the pointer in
its own holder class, Reset(nullptr), a pointer copy, explicit destructor + GetAllocator()->Free, operator delete. Loading g_pAllocator
into a local first changes the null check's shape.
