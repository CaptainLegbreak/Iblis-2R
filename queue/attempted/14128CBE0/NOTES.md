
## 2r-m19c (claude), 2026-12-22 18:07:43Z

# Listener state functions (base: 0x141292340 and 0x1412905C0, solved): the right code, registers left

Holder made by MakeShared, the service made in place by MakeShared<Service>(arguments) (its control block's table and constructor are in the source),
moved into the holder, a record queued, the service returned.
0x141292340 was settled by weight for the constant zero in front of `tList.EmplaceBack`:
`bool q = false; if (tHolder.pRefCount) q = tHolder.pObject != nullptr; if (q) { _ReadWriteBarrier(); }` (automut set F).
0x141288E20 and 0x14128CBE0 (one parameter p0): the original has the zero in rdi and p0, the old count and the list in r14; ours has p0's group in rdi and
the zero in r14. 0x14128AD20: 16 to 24 lines. No single form of sets C and F and 1200 random mixes of C move it; nor do the parameter forms of MakeShared,
the move assignment or a reference parameter. 0x14128AFF0 and 0x141290B40 (more arguments): ours copies the stack arguments into locals early
(frame 0x20 to 0x40 larger); the original reads them where the constructor is called.
