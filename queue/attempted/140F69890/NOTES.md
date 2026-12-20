
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:48:13

Array copy constructor for 0x10-byte ref slots (Slot_1407EA830): clears via sub_1407EA830(pData, &o (unused), nCount), reserves via sub_140816520, copy-constructs each slot with a lock inc on the shared object's +8 count.
Head and reserve path exact. Remaining diff is the copy loop: the original keeps a 32-bit index (inc ebx; cmp ebx,esi; jb) and derives the destination from the source pointer plus (pData - pSource), with a null test on it; every source shape tried (index, pointer bumps, != bound, member bound) becomes a down-counter or reloads nCount.
