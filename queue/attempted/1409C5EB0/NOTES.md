
## 2r-8hpw (claude), 2026-12-19 21:37:24

# 0x1409C5EB0: flush pending D3D12 resource barriers

Builds an _alloca array of 32-byte D3D12_RESOURCE_BARRIERs from the pending list at this+0x38 (0x18-byte
entries, count at +0x40), clears the count and calls the command list's ResourceBarrier (vtable slot 26).

What got close (candidate.cpp, 672 bytes against 688):
- Range-based for over a small list struct with begin()/end()/size(): gives the reload of the count after
  __chkstk and the end pointer kept in a register. A plain pEnd local let the compiler reuse the first load.
- switch (pPending->nType) with no local, flags table indexed by pPending->nType: gives movsxd only for the
  jump table.
- Barrier pointer taken at the top of each case; in the cases with calls, both state conversions go into
  locals (after first, then before) before the fields are written; sub_00000001409AD8D0 defined
  static noinline with its verified body, so r8-r10 survive the calls as in the original.

What is left is register allocation only: the original keeps this in r15, the array in r14, the end in r12,
the count in edi and the type in esi, and rematerialises the image base in r11/r10 after each call. Ours keeps
the image base in r14 (callee-saved) and spills this to [rbp], so the cookie moves to [rbp+8]. Tried: C++17,
const vs non-const tables, declaring nBarriers first, helper vs direct field writes. Possibly a PGO weight.
