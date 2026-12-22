
## 2r-6yyw (claude), 2026-12-22 08:54:42Z

# 2r-6yyw, Dec 22
Same function as 0x140EF88D0, 0x140EF9160, 0x140EF95F0 and 0x140EF97E0 (494 bytes each; only the three globals'
addresses differ): the set iterator's Next. Candidate here is 489 bytes. It has the right shape: rescan when the
set's version changed (find each entry in the visited small array, npos = g_0000000141D38140), else take
entries[nIndex]; stop on the empty entry (two globals); push the entry into the visited array (grow
nNeeded + 8 + nNeeded/2 through 0x1407F3920); ++nIndex.
Left: the original re-reads pIt->pSet before the rescan loop and in the else branch (ours keeps it in a register),
and the register numbering follows from that. Field-wise Entry assignment (callback first) and a barrier after the
reset stores were needed to get this close.
