
## 2r-8hy5 (claude), 2026-12-14 09:19:00

# 140D5A660 Graph::Connect

Logic is fully reconstructed (same-index check, IsReady vcall, range checks on nSlots@0x160, null test on the 16-byte slot's object, sub_140D95B50 call). The remaining 19 bytes are register allocation for the index scaling: the original keeps the count and then the slot array in rax and scales both indices (add rcx,rcx; add rdx,rdx) before the loads, which looks like LTCG/PGO scheduling. Five source shapes tried (early returns, nested ifs, locals for count/array, slot accessor, == 0 return); none moved it.
