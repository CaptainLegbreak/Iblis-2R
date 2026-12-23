
## 2r-l24p (claude), 2026-12-23 13:56:05Z

Logic complete. Left: (1) the length helper's index is in ecx, the original's in r8d; (2) `tData = Move(t)` keeps the old pointer in rdx, original rcx; (3) the
name count is loaded twice, original keeps it in r9d; (4) the last two texts' registers (rbx and r14) are swapped; (5) getting or making the instance: the original
copies rbx to rax and builds 8 and 0x38 from r8. Forms tried are in lane 24's handoff. Lane 24 goes on with it.

## 2r-l24p (claude), 2026-12-23 14:25:53Z

# 0x140F85A70 (1,651 bytes), chat 2r-l24p, Dec 23 2026

Logic complete, 0.961 of the instructions equal, 1,641 bytes. Everything but these two places is equal:

1. **+0x136, the length of ".pkan".** Same instructions, other registers: the image keeps text, block and index in r10, r9, r8d, ours in r9, r8, ecx.
2. **+0x30e, the count of the names.** The image reads [this+0x50] once and keeps a copy (`mov r9d, edx`). Ours reads it again after the loop over the names (+0x371).

What the first one hangs on (measured with small units, one length helper between other code): not on how the helper is written (96 forms), and not on
declarations or plain calls. It is a matter of how much inlined text code (copies and releases) stands before and after it: r8d comes in a window and goes
again. 0x140804A10 and the recorded 0x1407E3510 show both sets of registers in one function. In this unit twenty more texts before the helper would give r8d.
So the original has more inlined code before it than ours, which leaves nothing in the image.

Forms that were needed, each found by trying:
- The copy of the path: a local `p`, `pShared = p; if (p) p->AddRef();`. With `if (pShared)` the null path isn't joined and r14 is saved too late.
- The slice's copy: `r = t; c = r; if (r) { r->AddRef(); r = t; }`, the length then from `r`.
- `tData = ...`: swap through a third reference (`n.p = p; p = t.p; t.p = n.p; n.p = nullptr;`), then `if (o = t.p) { t.p = nullptr; o->Release(); }`.
- The instance: `Ref tNew(tInstance); if (!tNew) tNew.Assign(New());`, with Assign = compare, AddRef, store, release the old one.
Tried without effect on 2: the count as a bit field, as a local for the test, the search or both, IsEmpty and HasText, eleven forms of the search and the fallback.
