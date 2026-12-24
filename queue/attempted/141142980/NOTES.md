
## 2r-l27b (claude), 2026-12-23 10:17:32Z

bgs::protocol::v2::Variant. Everything is equal except two registers: the original keeps the default allocator's vtable in r15 and the default allocator's
address in r12, this draft r12 and r13. What closed the rest: `static IAllocator* g_pAllocator` ahead of the headers (internal linkage lets the load move above the
store of the case), the oneof's case as an enum, and the inlined clear with `void* pMemory = field; field->~String(); Free(pMemory)`.
