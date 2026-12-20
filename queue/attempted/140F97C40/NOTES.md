
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:29:05

Copy constructor: shared head reference (+0, lock inc at +8), then an array {pData, nSize, nCapacity} of 8-byte shared references copied like 140F69890: clear via sub_1407E6130 (verified prototype is (Counted** ppItems, int nFirst, int nEnd), called with 0, 0, nSize), reserve via sub_1407E61B0, then copy-construct each with lock inc.
Same unsolved copy-loop shape as 140F69890: the original keeps a 32-bit index (inc ebx; cmp ebx,edi; jb) and walks the destination with the source as dest + delta, with a null test on dest; it also saves r14 without using it (PGO/LTCG artefact). MSVC turns the loop into a down-counter.
