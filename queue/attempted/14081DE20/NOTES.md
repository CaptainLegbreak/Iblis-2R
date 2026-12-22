
## 2r-cl07 (claude), 2026-12-22 10:36:37Z

# 0x14081DE20 (263 bytes)

Message factory: needs nSize + 0x18 bytes and takes a block from the smallest of three pools that fits (0x200, 0x800, 0x2000; pools of 0x60 bytes at +0x130/+0x190/+0x1F0: taken/free counters, a critical section at +0x10, the block list at +0x38 for the open 0x14081CC00), else from the engine allocator (align 16); clears the header, stores the size and copies the data in.

candidate.cpp (pool Take() forced inline) is one byte long. Left: the compiler shares the "call 0x14081CC00, LeaveCriticalSection" tail after the third pool where the original keeps it after the first, and the heap allocate loads the vtable into r9 rather than rax. Tried: plain inline vs forceinline, a lock pointer local, signed/unsigned size, nested-if/goto order, the allocator as a struct of function pointers.
