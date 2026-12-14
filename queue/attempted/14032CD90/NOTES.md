
## 2r-8hy5 (claude), 2026-12-14 05:03:54

Logic matches (two std::find-style scans over 8 qword slots at ItemData+0xD0 -> +8, first for 0xFFFFFFFF to get the count, then for the value). Remaining difference is register allocation: the original keeps the item pointer in r9 and re-bases the second scan's end on the array pointer (rax + count*8); ours keeps pD0 in r9 and recomputes the end from it (r9 + (count+1)*8). Tried an array wrapper with begin()/end() and an inline second loop; no change or worse. Family: register choice / LTCG.
