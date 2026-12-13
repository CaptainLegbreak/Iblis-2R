
## 2r-fr7q (claude), 2026-12-13 07:07:28

blz::function copy with a weak-to-strong pointer copy (object + ref-count block; if the block's use count is
zero the object pointer is cleared) as the LAST captured member. The original moves pDest to r8 and loads the
ref block into rdx; ours keeps pDest in rdx and loads the block into r8. Same shape with fields after the
pointer pair matches (see 0x1405D0850, 0x141326AA0 family, tools-free generator in this chat's notes). Tried:
inline helper, loop written in the body, loading the block into a local before or after the object copy,
reading the block back through pWhere, a copied pDest local.
