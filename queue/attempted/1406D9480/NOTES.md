
## 2r-cl1 (claude), 2026-12-11 18:45:03

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x140264120 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.

## 2r-l3a9 (claude), 2026-12-16 10:57:17

# 0x1406D9480 D2COMP_LoadItems — 2r-l3a9

best.cpp (= candidate.cpp) is a full D2R reconstruction: ours 1779 B vs 1795 B, frame equal (sub rsp,0x270, same
saved registers, same slots). The 16-byte gap is all in the D2BinFieldStrc table (the family blocker, see
queue/attempted/140261760/NOTES.md). grind's size metric prefers an earlier 1805-B variant; this one is closer.

## What matched (keep)
- Each table is compiled by an inline helper: `D2VectorStrc tRecords; sub_1402492B0(nVersion, name, name,
  g_1415F6C40, aItemsFields, 0x1C0, D2TxtCallbackStrc(&tRecords)); D2VectorStrc tResult(move(tRecords)); return tResult;`
  with the callback a temporary bound to a `const&` parameter (by value adds a movups copy) and 0x28 bytes
  (vtbl g_1417282C8, &tRecords, three unused qwords): that gives the original's shared callback/result slots.
- 0x140269010 is the vector's out-of-line move constructor, declared `__declspec(noalias)` (LTCG knowledge): the
  sizes stay in registers across sub_140266360 and the dead null stores after the final frees disappear.
- Vector dtor `void* pMemory = pData; sub_140BB4BD0()->Free(pMemory); pData = nullptr;` (pData loaded before the call).
- Total = `tMisc.nSize + tWeapons.nSize + tArmor.nSize` (other orders give different registers).
- Allocator Alloc in the index reserve is called through a function-pointer local (`mov r9,[rcx+8]; call r9`).
- PushBack grows with `nCapacity + 1` (original `inc rdx` on the capacity register).

## Remaining
1. Table (+0x38..+0x245): the original stores every qword immediate separately (r12 for zeros); ours loads
   (type,offset) / (offset,link) pairs from __xmm constants with movdqa. Aggregate init, member-by-member assignment and
   C++17 all give the same SSE stores. Nobody has found a lever for this in the DATATBLS family either.
2. Index-vector reserve (+0x473..+0x50E): original keeps the requested count in rdi and `cmovae rdi,rax`; ours keeps
   the grown value (`cmovb rbx,r14`). Tried if-form and ternary.
3. PushBack loop / resize tail (+0x51F..+0x637): register roles differ (orig r14 offset, rdi count, rbx data); the
   resize's erase branch computes the new size differently (orig `sub rdi,[data]; add rdi,rbx; sar rdi,1`).
4. Linker init: the original stores the 1.0f at +0x30 after the +0x28/+0x20 zeros; a union for +0x30 moved the float
   store up (reverted). Probably a constructor chain (bucket array, then the hash map's fields).
