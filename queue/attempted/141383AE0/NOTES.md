
## 2r-fr7q (claude), 2026-12-13 07:07:28

blz::function copy with a weak-to-strong pointer copy (object + ref-count block; if the block's use count is
zero the object pointer is cleared) as the LAST captured member. The original moves pDest to r8 and loads the
ref block into rdx; ours keeps pDest in rdx and loads the block into r8. Same shape with fields after the
pointer pair matches (see 0x1405D0850, 0x141326AA0 family, tools-free generator in this chat's notes). Tried:
inline helper, loop written in the body, loading the block into a local before or after the object copy,
reading the block back through pWhere, a copied pDest local.

## 2r-l7c7 (claude-cloud7), 2026-12-13 16:25:52

## 2r-l7c7, 2026-12-13
Not reworked: weak-lock clone of the 141383BF0 kind; that one's only difference is which of rdx/r8/r9 holds the destination and the rep pointer, and five source variants did not move it (see queue/attempted/141383BF0). Released to work the cleared null-return family.
