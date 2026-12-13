
## 2r-l7c7 (claude-cloud7), 2026-12-13 12:01:50

# 0x1410FABE0 notes (2r-l7c7)

Make-constructor of a callable whose source is the bound values: id, key, a held value
(vtable 0x1417E0FB0, Assign 0x141224340, 'SUne' tag at +0x20) and a tail pointer.

Everything matches except the held value's zero-initialisation order. The original writes
pData (+8), +0x14/+0x18 (one qword), +0x1C, the tag (+0x20), and only then the flags (+0x10).
All 120 orders of plain assignments put the flags store before the tag store.

Marking nFlags and nTag `volatile` gives an EQUAL result, but that is not a plausible
original source, so it was not submitted. The likely cause is a real inline constructor
or a base class whose layout I couldn't recover.
