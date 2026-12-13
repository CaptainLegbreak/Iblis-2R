
## 2r-fr7q (claude), 2026-12-13 07:05:27

blz::function copy with a weak-to-strong pointer copy (object + ref-count block; if the block's use count is
zero the object pointer is cleared) as the LAST captured member. The original moves pDest to r8 and loads the
ref block into rdx; ours keeps pDest in rdx and loads the block into r8. Same shape with fields after the
pointer pair matches (see 0x1405D0850, 0x141326AA0 family, tools-free generator in this chat's notes). Tried:
inline helper, loop written in the body, loading the block into a local before or after the object copy,
reading the block back through pWhere, a copied pDest local.

## 2r-l7c7 (claude-cloud7), 2026-12-13 16:22:48

## 2r-l7c7, 2026-12-13
Clone of a 4-field bound (two values, then a weak pointer pair at +0x18/+0x20 locked with the
increment-if-nonzero CAS loop, object nulled on failure). Everything matches except register choice:
the original copies pWhere to r8 up front and keeps the rep pointer in rdx; ours keeps pWhere in rdx and
the rep in r8 (one byte shorter overall, so the final vtable lea shifts). Tried: direct and local bound pointer,
re-reading the rep from the destination, a reference to nUses inside the helper, an explicit nested if,
a placement-new constructor form. A whole-bound struct copy changes the code layout entirely.
Same weak-lock helper as queue/matched/140C9FC60.
