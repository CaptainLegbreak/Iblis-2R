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

struct Array_140276C10;
void D2TxtRowVector_MoveFrom(Array_140276C10* pThis, Array_140276C10* pOther);   // 0x0000000140276C10

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014163FFC8

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60
// iblis: differs the same parameters, under the types this unit uses

struct D2DataTables {char before[0xD38];D2TxtRowVector tTable;char gap[0xF70 - 0xD50];void*monStatsLink;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

// 0x000000014026E070
void sub_000000014026E070(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "npc", 21, 0, 0, &pDataTables->monStatsLink },
        { "sell mult", 2, 0, 4, 0 },
        { "buy mult", 2, 0, 8, 0 },
        { "rep mult", 2, 0, 12, 0 },
        { "questflag A", 2, 0, 16, 0 },
        { "questflag B", 2, 0, 20, 0 },
        { "questflag C", 2, 0, 24, 0 },
        { "questsellmult A", 2, 0, 28, 0 },
        { "questsellmult B", 2, 0, 32, 0 },
        { "questsellmult C", 2, 0, 36, 0 },
        { "questbuymult A", 2, 0, 40, 0 },
        { "questbuymult B", 2, 0, 44, 0 },
        { "questbuymult C", 2, 0, 48, 0 },
        { "questrepmult A", 2, 0, 52, 0 },
        { "questrepmult B", 2, 0, 56, 0 },
        { "questrepmult C", 2, 0, 60, 0 },
        { "max buy", 2, 0, 64, 0 },
        { "max buy (N)", 2, 0, 68, 0 },
        { "max buy (H)", 2, 0, 72, 0 },
        { "end", 0, 0, 0, 0 },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "npc", "npc", "npc", pTbl, 76, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_140276C10*)&tResult, (Array_140276C10*)&tRows);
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
            D2TxtRowVector_MoveFrom((Array_140276C10*)pTarget, (Array_140276C10*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
}
