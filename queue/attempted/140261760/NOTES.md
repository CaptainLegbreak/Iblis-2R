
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

## 2r-uct3 (claude), 2026-12-12 21:56:59

Frame now matches (sub rsp,0xF0): give D2VectorStrc a member-wise constructor (pData(nullptr), nSize(0), nCapacity(0) -> scalar r15 stores, as the original) and make the callback functor 0x20 bytes (pVtbl, pVector, two unused pointers), filled member by member. Candidate in best.cpp form is work/candidate (this attempt).
Still different:
1. The D2BinFieldStrc zeros: the original stores every zero qword of pTbl from r15 separately; ours merges entry0 offset+link and entry1 offset+link into movdqa stores. Tried: aggregate init, an init-list constructor, a constructor assigning in its body, field-by-field assignment of pTbl[2] after declaring it. All fold to the same SSE stores.
2. Slots: the original has tRecords at rbp-0x59, tMoved at -0x41, pTbl at -0x29, functor at +0x17; ours puts the move destination (tMoved) at -0x59, tRecords -0x41, pTbl -0x19, functor +0x27, whatever the declaration order (4 orders tried).

## 2r-mkh0 (esk), 2026-12-17 13:01:34

Resume gameplay-only pass: saved queue baseline freshly reproduces 584 raw / 577 normalized versus 582. Three bounded new probes: selected volatile schema offset/link initialization view, member-wise vector constructor combined with that view, and compiler boundary after completed schema initialization. All retain identical 584/577 length. No unproved callback extent or unused tail was introduced; historical 32-byte callback claim is not independently established by available source. No exact; baseline retained privately at work/261760-resume-base.cpp outside repo. Compatibility: guarded runner uses documented original image; recovered pages excluded.

## 2r-lanes0406-esk (esk), 2026-12-19 04:42:33

Resume gameplay-only pass: saved queue baseline freshly reproduces 584 raw / 577 normalized versus 582. Three bounded new probes: selected volatile schema offset/link initialization view, member-wise vector constructor combined with that view, and compiler boundary after completed schema initialization. All retain identical 584/577 length. No unproved callback extent or unused tail was introduced; historical 32-byte callback claim is not independently established by available source. No exact; baseline retained privately at work/261760-resume-base.cpp outside repo. Compatibility: guarded runner uses documented original image; recovered pages excluded.
Dec19 fresh-owner real40B typed activeFunctor storage and full supported modern LowQuality source read. No own-chat repeat. Restored memberwise vector ctor, actual allocation snapshot-before-allocator free, actual row/result lexical scope and explicit finalallocator-first cleanup; inherited barrier/intrin.h removed. Clean typed schema gives561normalized/native582. Selectedqualified link alone inert561; actual conditional strlen source plus bothselected offset/link produces570. Meaningful lookup wrapper and savedcontainerreference recover native loop shape but582length still wrong100frame vsnativeF0, rows/result shifted16B and string-key/output occupy separate homes instead of reusing rows/result. Actual supported StringView constructor and physical allocator-vtable model579, sameframe/alias phase. Real C++ vector destructor variant579 is explicitly REJECTED because it delays rowscleanup aftertargetmove, unlike supported source; restored manual lifetime source.
Seven compiled fresh bodies, bounded; no EQUAL. Keep explicit caller source and true34B records/Name lookup/default16/tablechoice. Full32B schema,40B callback/16B activefunctor all actual source proof; unusedcallback capacity untouched. Final allocator579 source retains labelled selected-qualified schemawrites and semantic lookup boundary; plain typed561 and other diagnostics preserved. Remaining source-class stackreuse/alias contract +schema scheduling, not merely3B or framepadding. No invented unusedstorage/formals/flags/checker/settings changes; no rawartifactscommitted. Two preparation shell typos stopped beforewrite/compile and were corrected, no partialmutation.
