
## 2r-cx7a (claude), 2026-12-22 10:34:39Z

Three instructions from equal: everything matches but the first use of the default allocator inlined in mutable_field3 (a oneof string): the original does mov rcx,r15 (&g_DefaultAllocator); mov [g_DefaultAllocator],r14 (vtable); mov [g_pAllocator],rcx, ours stores the vtable and the pointer with r14 and r15 exchanged. The allocator's global has to be read before the case is set to 3 (LTCG knew they don't alias), as in the solved 0x1411712F0; with a plain GetAllocator() after the case is set the registers are right and only that load/store pair is the other way round (work/141189EE0/e1). Tried 15 spellings of the first use, barriers.py on five of them, automut on one.
