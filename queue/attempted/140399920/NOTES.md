
## 2r-7a4c (claude), 2026-12-22 12:58:15Z

# 0x140399920 notes

Walks the units of the given unit's room (+0xA8, next at +0x160) for an object (type 2) of class nClassId whose coordinates equal the unit's, then calls 0x14027F320(object, 2) and tail-calls 0x14027E980(object). Coordinates come from the usual static/dynamic path split (GetCoords as in 0x140371E30), the unit side asserted.

Why released: the original keeps the full type dispatch for the object although it is known to be type 2 (it even emits `sub eax,eax` / `je`), and keeps the static-path pair in a stack slot. That is the signature of a coords function the link inlined (LTCG), not one the compiler inlined; a source inline folds the dispatch away (ours is 57 bytes shorter).
