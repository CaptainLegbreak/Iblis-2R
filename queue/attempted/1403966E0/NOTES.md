
## 2r-l38k (claude), 2026-12-24 02:51:46Z

# 0x1403966E0 OBJMODE_DropFromChestTCWithQuality (D2R form of Codex 1.14d 0x00585B90), 1012 B

candidate.cpp is 1011 bytes (after the dropped FOG_DisplayHalt arguments), same block layout; left is register
choice (the image keeps the data tables in r15 and the act in r12/r13, ours in r13/r12/r15) and the order of the
three clamps in the treasure-class lookup.
D2R facts it uses: the version byte is game +0x106 (read from pOp->pGame for table lookups and from the object's
game, hObject+0xD8, for "alternate" = version != 1); difficulty is game +0x104. The chest act levels come from data
tables +0x100 (0x8C-byte records, min level id +0xC, max +0x10, count +0x108) instead of Codex's static array;
the chest treasure classes are data tables +0xDE0 + difficulty*0x90, a pointer to [act][3] records, each index
clamped (difficulty and index to 0..2, act to count-1). 0x1402EB4E0 (verified as void, but it ends in a tail call)
gives the area's monster level; the min/max use 0x140257E10's normal[]/alternate[] shorts (1 when difficulty >= 3 or
no record) and need __forceinline or MSVC outlines them. abs() for the level spread (cdq/xor/sub). The object-txt
assert has an inner `type == 2` assert of its own. climb.py: wrap on pTables only (59.5 -> 53.5).
