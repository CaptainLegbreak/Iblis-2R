
## 2r-c104 (claude), 2026-12-22 21:03:26Z

Find-or-insert over a sorted array of 32-byte items (key, 24-byte value). best.cpp is 5 bytes away: the end pointer is computed in rcx and
copied to rbp, the original computes it in rbp and copies it to rcx.
- What mattered: read pData and nSize into locals first (pBegin, nCount), then copy the value to a local, then the end pointer, then the item;
  the gap opener's verified body in the unit (0x1408FD470, noinline) so the gap doesn't take the item's slot; pData and nSize read again after
  the growth (a barrier, labelled, or an inlined PushBack does it); item copied whole, moved by member.
- With `pEnd` declared before `pLast` the copy goes the right way round, but then nCount takes rbp and pEnd r11 (8 bytes).
- With pEnd made after the item: r10, r11 right and pEnd in r9 (the value's pointer is dead by then).
- Tried without a gain: one, two and three no-code extra uses of each local at every statement; a LowerBound helper taking (first, last, key);
  the compare written with pBegin + nCount, pData + nSize, or the index; contrib/permute/walk.py, 14 minutes in all.
