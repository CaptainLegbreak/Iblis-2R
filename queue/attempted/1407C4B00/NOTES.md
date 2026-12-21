
## 2r-cl07 (claude), 2026-12-21 03:27:05Z

Shape (read from the disassembly, not compiled to a match): out-param factory. Gets the manager (0x1407C14D0) twice,
locks a weak reference from the by-value argument (CAS increment-if-nonzero on uses at +8), allocates a 0x48-byte
task from the manager's allocator at +0x1A8 (slot 1, size 0x48 align 8), sets its fields and vtable, AddRefs a 16-bit
count at +0x28 and sets byte +0x2B, replaces the task's type-erased callable at +0x10 (small buffer at +0x18,
destroy slot 0, free through the allocator at +8 slot 4) with a 0x20-byte callable holding the locked pointer pair
and arg +0x10, queues it (0x1407C1130 with the manager's +0x1A0, flag 1), then releases the by-value shared argument.
Needs hand-written shared/weak control-block classes (no STL headers in the toolchain).
