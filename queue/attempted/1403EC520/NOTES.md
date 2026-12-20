
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:35:18

# 0x1403EC520: run an object's operate function

Candidate is right except 2 bytes: the two assert blocks are laid out in the other order. Retail puts the
type assert's block first and the null assert's block second; ours (D2_ASSERT(pObject); then
D2_ASSERT(pObject->dwUnitType == UNIT_OBJECT)) puts null first, so the two je/jne displacements differ.
Everything else is identical once the dropped assert arguments are removed.

Tried: type assert in an inline OBJECTS_GetObjectsTxt helper; D2_ASSERT(!pObject || type) before D2_ASSERT(pObject);
early-return form (worse). None moved the blocks. The verified 0x14026E470 has the same two asserts with null first,
so this may come from the profile (block order) rather than the source.
