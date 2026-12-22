
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:10:36Z

# 0x1400DF040 (unit's entry by key, -1 = current key, and id: binary search then scan)

Shape found: one merged D2_ASSERT(pUnit && pUnit->pTable) (the empty-string argument is the approved FOG_DisplayHalt
drop), lower bound as first/last pointers with mid = first + (last - first) / 2, then a forward scan. Two gaps:
- the image reloads the entry count for the scan's end (base kept in r10); our compile reuses it. candidate.cpp
  forces the reload with a volatile read (non-original; likely LTCG inlining the search late);
- even then 18 bytes differ: the image loads the count into rax and copies it to r8 for the end pointer
  (`mov rax,[rdi+0x30]; mov r10,rcx; mov r8,rax`), ours loads straight into r8. Orders of the setup tried.
