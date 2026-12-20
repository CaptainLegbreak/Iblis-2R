
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:17:27

# 0x1408D7600 notes (lane 7, 2r-l7c7)

Uninitialized move of a range of 0x70-byte entries: two qwords, two 16-byte vectors, then eight owned pointers
that are moved and cleared in the source. Returns the destination end.

Best source (candidate.cpp): differs only in the register of the second 16-byte copy (ours xmm0, original xmm1).
- Copying both vectors as one 32-byte struct (or memcpy) gets xmm0/xmm1 right but MSVC then strength-reduces the
  loop with a src-minus-dest register, which the original doesn't.
- Tried: chained clear order, one 8-pointer loop, keyed entry with an inline value move, loop increment orders,
  references, temporaries. None gave both.
