
## 2r-m19c (claude), 2026-12-22 18:07:43Z

# Listener state functions (base: 0x1413188A0 and 0x141316B20, solved): the right code, registers left

Holder made by MakeShared, the service made in place by MakeShared<Service>(arguments) (its control block's table and constructor are in the source),
moved into the holder, a record queued, the service returned.
0x1413188A0 was settled by weight for the constant zero in front of `tList.EmplaceBack`:
`bool q = false; if (tHolder.pRefCount) q = tHolder.pObject != nullptr; if (q) { _ReadWriteBarrier(); }` (automut set F).
0x14130F410 and 0x141313170 (one parameter p0): the original has the zero in rdi and p0, the old count and the list in r14; ours has p0's group in rdi and
the zero in r14. 0x1413112B0: 16 to 24 lines. No single form of sets C and F and 1200 random mixes of C move it; nor do the parameter forms of MakeShared,
the move assignment or a reference parameter. 0x141311580 and 0x1413170A0 (more arguments): ours copies the stack arguments into locals early
(frame 0x20 to 0x40 larger); the original reads them where the constructor is called.
