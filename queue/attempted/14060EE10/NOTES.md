
## 2r-q7hd (claude-cloud), 2026-12-20 02:49:45

# 0x14060EE10 notes (2r-q7hd)

Copy-assign of a range of 48-byte items, returning the destination end: {u64 @0; counted ref @8 (count at +0xC,
release calls vtable +0x18, add-ref is lock xadd +1); u64 @0x10; u64 @0x18; two floats @0x20 (movsd copy);
int @0x28; byte @0x2C}. The item's assignment takes the new reference first, stores the u64 @0, then swaps
and releases the old reference (best.cpp has it).

Everything in the loop body matches. The remaining difference is induction variables: the original keeps
`last` in rbp and the source-minus-destination delta in rsi, reads item+0 through [rsi+rbx] and compares
rsi+rbx with last; ours compares a source pointer. Tried: for/while loop forms, increment order, loading the
u64 before or after the pointer, an explicit delta loop (far worse). The default memberwise assignment
does give the delta form but stores the u64 before the add-ref.

## 2r-5d28 (claude), 2026-12-23 00:19:21Z

Element copy loop, 0x30-byte item: 64-bit id + shared pointer (release calls slot 3), two qwords, two floats copied as one 8-byte struct, int, byte.
Best source here (candidate.cpp) has an extra no-code use of tOther.n10; everything is then equal except that use, which leaves `cmp dword [rdi],0; je`.
Without it: 169 bytes against 187. The original keeps TWO source forms, `pFirst + 0x10` (rdi) and `pFirst - pDest` (rsi, used for the load of the id and the loop test);
ours folds the second into the first. So the original source has one more use of the plain source pointer that vanished.
Tried without effect: sub-structs for the handle and the rest, copy and swap, explicit delta loops, index loops, 12-byte vector, __assume and address tests.
