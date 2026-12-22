
## 2r-7a4c (claude), 2026-12-22 11:13:28Z

# 0x140C54700 notes

Builds a local array (the 0x20-byte message array that 0x140C38D90 grows), reserves 1, appends one message
(vtable 0x1417CBD98, cleared, has-bit 1 set, field +0x18 = source +0x18 from the third argument), hands
the array to 0x140C47900 with (*this)+0xF0, sets this+0x20, then destroys the array (Destroy(0) per
element, Free through 0x140BB4BD0 unless bit 63 of the capacity word is set). Arg 2 is unused.

candidate.cpp (array ctor storing three zero qwords, inline Add + Init with the same store order as
0x140C38D90's loop, memset for the has-bits word so the |= 1 stays, destructor caching pData) has the same
size and the same frame. Still different:
- the original loads the vtable into rcx right after reading the count and stores the new count after the
  element address is computed; ours loads it into rax later and stores the count first;
- element stores: original `[+8]` then `[+0x14]`, ours the other way round;
- destructor loop: the original copies pData to rbx before computing the end; ours rotates the copy past
  the empty check.
Tried: `= {}` init (xmm store), placement new (adds a null check), plain `n10 = 0` (folds into `= 1`),
three other store orders, a separate `++nCount`, and an explicit loop variable before the end pointer.
