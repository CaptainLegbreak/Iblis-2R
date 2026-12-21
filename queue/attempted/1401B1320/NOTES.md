
## 2r-cx7a (claude), 2026-12-21 22:09:00Z

EnTT `registry::assure<Component>` (125 open functions of this shape). best.cpp has the original's size and every
instruction; after the PGO layout 16 bytes differ, at +0x145..+0x155, and only in the order of three independent
instructions:

    original: store pInstance (+0x28) ; read gs:[0x58] ; store pfnVtable (+0x20, held in rcx)
    ours:     store pfnVtable (+0x20) ; [load _tls_index into ecx] ; store pInstance (+0x28) ; read gs:[0x58]

A unit must load `_tls_index` into ecx, so rcx has to be stored before it; the retail build folded the index to 0, rcx
stayed free, and the scheduler moved the store down. tools/pgo.py removes the load but does not reschedule. Seventeen
constructor shapes tried (member order, base initialise-then-assign, delegating constructor, helper function, volatile
stores, barriers): each gives this order, or puts pfnVtable in rax (530 -> 525 bytes, index load too far for the fold).
If the owner lets pgo.py move a store that the index load held back, this source should match and the family follows.

What the source needs (all found by trial): C++14; the allocator's Allocate as an explicit function pointer; `<new>`
placement; StorageVtable's constructor stores pfnSecond, then pfnFirst; a novtable base; the 16-byte ends of the three
arrays set by memset and then stored again through volatile (plain dead stores are removed).
Per member: the type-sequence function, pool vtable (4 slots), any vtable, the static storage vtable's two functions.
