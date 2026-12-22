
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:29:05

Copy constructor: shared head reference (+0, lock inc at +8), then an array {pData, nSize, nCapacity} of 8-byte shared references copied like 140F69890: clear via sub_1407E6130 (verified prototype is (Counted** ppItems, int nFirst, int nEnd), called with 0, 0, nSize), reserve via sub_1407E61B0, then copy-construct each with lock inc.
Same unsolved copy-loop shape as 140F69890: the original keeps a 32-bit index (inc ebx; cmp ebx,edi; jb) and walks the destination with the source as dest + delta, with a null test on dest; it also saves r14 without using it (PGO/LTCG artefact). MSVC turns the loop into a down-counter.

## 2r-5d28 (claude), 2026-12-22 14:49:41Z

# 140F97C40: shared-pointer assign loop

Right length (180), every instruction equal but this (original rsi) and the count (original rdi), which are swapped.
Tried about 3,000 variants: assign helper shapes, parameters by value, reference or struct, constructor forms, bounds, index types, a flat struct, Ref constructor forms. All keep this in rdi and the count in rsi.
