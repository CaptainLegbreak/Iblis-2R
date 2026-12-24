
## 2r-cl1 (claude), 2026-12-11 18:13:47

DATATBLS_LoadLowQualityItemsTxt (D2R, per data-table version; the other DATATBLS_Load*Txt share this frame):
- sub_140203F60(nVersion, "lowqualityitems" x3, pTbl, 0x22, &tCallback): rcx is still nVersion. tCallback is a
  functor object {pVtbl = g_14163BF10 (a vtable of code pointers in .rdata), &tRecords}, apparently 0x20 bytes (with
  two unused pointers the frame becomes 0xF0, as in the original).
- Engine vector {pData, nSize, nCapacity (top bit = not owned)} with a member-wise constructor (that gives the scalar
  r15 stores). Move-construct a temporary from tRecords (sub_140220750), free tRecords (sets pData = 0), move-assign into
  pDataTables+0x16A8 (self check, free old, sub_140220750), free the temporary.
- Records of 0x22 bytes: inline strlen, string view {ptr,len} in tRecords' slot, sub_140478500(table, &pEntry, &view),
  table = g_141DEBF76 ? g_14190A3C0 : g_14190A3E0, wTblId (+0x20) = pEntry ? pEntry->+0x18 : g_14189F6E4.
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

## 2r-lanes0709-esk (esk), 2026-12-19 05:31:43

FIDELITY WARNING: inherited best.cpp is NOT a faithful baseline. Its void Find(table,Entry**8B,key) declaration provides only8B output while independently verified4C3BF0 proves the actual hidden-return Result is32B (entry,node,tail[2]). That inherited8B contract is REJECTED; do not adopt its closer score or treat it as a valid stack model. Officialprotocol may preserve that old best because distance favors unsafe source; the complete faithful32B baseline is embedded below for portable future ownership.

Fresh-owner three grounded correct-contract probes, with actualtyped40Bcallback/plain32Bschema/realGetter/physicalallocator: Result32 +reference key565normalized (trueF0frame but nativeR15zero vsourRSIzero/globalRA phase); canonicalbyvalue16Bkey580normalized (100frame vsnativeF0, additional key-copy homes); actualmatched4C3BF0-style prvalue field construction607normalized (worse). No EQUAL. Byvalue580 is retained candidate, true-result32-* files preserve all three correct-output models. No qualifier/barrier/padding/narrowing/tool/flags/assert changes; wrong8B output was NEVER compiled by this attempt. One readonlyinspection confirmed unsafe historicalbest remains in work; no manualqueue/score edits. Do not call580 isolated2B miss: frame+copy/RA phases differ.

Faithful portable canonicalbyvalue/true32B-output source (negative580normalized):
```cpp
#include "D2Assert.h"
using Size = unsigned long long;

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140220750

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014163BF10

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

struct D2DataTables
{
    unsigned char pad0x0[0x16A8];
    D2TxtRowVector tTable;   // +0x16A8
};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

extern "C" Size strlen(const char*);
inline Size Length(const char*s){Size n;if(*s)n=strlen(s);else n=0;return n;}
struct NameView{const char*data;Size length;NameView(const char*s){data=s;length=Length(s);}};
struct Entry{char prefix[0x18];unsigned short id;};
struct FindResult{Entry*entry;void*node;void*tail[2];};
struct LookupTable{char prefix[0x20];FindResult Find(NameView); // 0x0000000140478500
// iblis: differs true32B hidden-result +actual16B typeddata/length key view proven by matched4C3BF0; canonicalbyvalue Find retained, same Win64 RCXtable/RDXoutput/R8key, no callee body/purity/clobber claim.
};
extern bool g_0000000141DEBF76; // 0x0000000141DEBF76
extern LookupTable g_000000014190A3C0; // 0x000000014190A3C0
extern LookupTable g_000000014190A3E0; // 0x000000014190A3E0
extern unsigned short g_000000014189F6E4; // 0x000000014189F6E4
inline unsigned short Lookup(const NameView&view){auto table=g_0000000141DEBF76?&g_000000014190A3C0:&g_000000014190A3E0;FindResult result=table->Find(view);if(result.entry)return result.entry->id;return g_000000014189F6E4;}
struct LowQualityRecord{char name[32];unsigned short stringId;};
// True34B rows; no inline/local recordbuffer and no artificialpadding.
// 0x000000014021A860
void DATATBLS_LoadLowQualityItemsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[]={{"Name",1,31,0,nullptr},{"end",0,0,0,nullptr}};

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "lowqualityitems", "lowqualityitems", "lowqualityitems", pTbl, 0x22, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pTarget, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
    auto table=&pDataTables->tTable;
    auto record=static_cast<LowQualityRecord*>(table->pData);
    auto end=record+table->nSize;
    for(;record!=end;++record){NameView name(record->name);record->stringId=Lookup(name);}

}

```
