
## 2r-cl1 (claude), 2026-12-11 18:13:47

DATATBLS_LoadLowQualityItemsTxt (D2R, per data-table version; the other DATATBLS_Load*Txt share this frame):
- sub_1402492B0(nVersion, "lowqualityitems" x3, pTbl, 0x22, &tCallback): rcx is still nVersion. tCallback is a
  functor object {pVtbl = g_141728268 (a vtable of code pointers in .rdata), &tRecords}, apparently 0x20 bytes (with
  two unused pointers the frame becomes 0xF0, as in the original).
- Engine vector {pData, nSize, nCapacity (top bit = not owned)} with a member-wise constructor (that gives the scalar
  r15 stores). Move-construct a temporary from tRecords (sub_140267630), free tRecords (sets pData = 0), move-assign into
  pDataTables+0x16A8 (self check, free old, sub_140267630), free the temporary.
- Records of 0x22 bytes: inline strlen, string view {ptr,len} in tRecords' slot, sub_1404C4480(table, &pEntry, &view),
  table = g_141EDB11E ? g_1419F95B0 : g_1419F95D0, wTblId (+0x20) = pEntry ? pEntry->+0x18 : g_14198E774.
Best source: everything but the D2BinFieldStrc table init. The original stores each zero field of pTbl as its own
qword (`mov [rbp-0x19], r15` ... `mov [rbp-0x11], r15`, scattered); ours merges the adjacent zero pairs into
`movdqa xmm0` stores (21 bytes shorter after LTCG removal). Tried: aggregate init, a D2BinFieldStrc constructor,
reordering declarations, the functor as a temporary. Next idea: fill pTbl some other way (a helper/ctor that is not
inlined as constant stores, or entries assigned one statement at a time with other work between).
