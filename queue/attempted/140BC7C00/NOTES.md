
## 2r-7a4c (claude), 2026-12-13 23:44:10

# 0x140BC7C00 (allocate a new pool page; header placed after the blocks)

Page header: pNext/pPrev self-linked, pFree 0, byte count, block size, block count, full flag, base pointer at +0x28. Allocator called through its raw vtable slot (loaded into r9). Pool's total block count at +0x8C grows by the blocks per page.

Closest: same size, 29 bytes differ in store scheduling: the original stores pNext, pPrev, then the base pointer; ours stores the base pointer first. Tried several store orders, an inline Init member, chained assignment, a link base class with a constructor.
