
## 2r-7a4c (claude), 2026-12-22 19:12:48Z

# 0x140806BE0 notes

Same family as 0x140800140 (best.cpp starts from its verified source): copies the counted name (Ref, lock inc),
settles it (0x1407E4FE0 unshare, 0x1407F01C0, 0x1407E4C80) when it has characters, then calls the table's slot 6
(+0x30) with (this, result, &{chars, capacity & 0x3FFFFFFF}, bool, 5th arg) and releases the copy; returns the
hidden result.

Left: the original keeps the copied body pointer in rbx from after the settle step through the call and into the
release test (it reloads only after the last reference drops), puts the copy in rdx's home slot, and loads the
virtual before building the view. cl reloads the body from the copy after the call. Tried: view built inline, view as
a temporary from the body pointer.
