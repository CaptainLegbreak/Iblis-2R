Scalar deleting destructor whose first member destruction is a heap string (+0x58, capacity +0x68, negative = not
owned). Written flat, MSVC hoisted the capacity compare above the vtable store; a volatile vtable member did not
change that, and a _ReadWriteBarrier after the store fixed the order but left `mov rdi,rcx` one instruction early.
Moving the string's destruction into a `__forceinline` helper (its inlined destructor) reproduced the original's
order exactly, with no barrier.
