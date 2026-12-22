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
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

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

struct Array_1402BDC80;
void D2TxtRowVector_MoveFrom(Array_1402BDC80* pThis, Array_1402BDC80* pOther);   // 0x00000001402BDC80

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014172A490

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables {char before[0x1178];D2TxtRowVector tTable;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

// 0x00000001402B9D70
void sub_00000001402B9D70(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "AC", 2, 0, 0, 0 },
        { "AC(N)", 2, 0, 4, 0 },
        { "AC(H)", 2, 0, 8, 0 },
        { "TH", 2, 0, 24, 0 },
        { "TH(N)", 2, 0, 28, 0 },
        { "TH(H)", 2, 0, 32, 0 },
        { "HP", 2, 0, 48, 0 },
        { "HP(N)", 2, 0, 52, 0 },
        { "HP(H)", 2, 0, 56, 0 },
        { "DM", 2, 0, 72, 0 },
        { "DM(N)", 2, 0, 76, 0 },
        { "DM(H)", 2, 0, 80, 0 },
        { "XP", 2, 0, 96, 0 },
        { "XP(N)", 2, 0, 100, 0 },
        { "XP(H)", 2, 0, 104, 0 },
        { "L-AC", 2, 0, 12, 0 },
        { "L-AC(N)", 2, 0, 16, 0 },
        { "L-AC(H)", 2, 0, 20, 0 },
        { "L-TH", 2, 0, 36, 0 },
        { "L-TH(N)", 2, 0, 40, 0 },
        { "L-TH(H)", 2, 0, 44, 0 },
        { "L-HP", 2, 0, 60, 0 },
        { "L-HP(N)", 2, 0, 64, 0 },
        { "L-HP(H)", 2, 0, 68, 0 },
        { "L-DM", 2, 0, 84, 0 },
        { "L-DM(N)", 2, 0, 88, 0 },
        { "L-DM(H)", 2, 0, 92, 0 },
        { "L-XP", 2, 0, 108, 0 },
        { "L-XP(N)", 2, 0, 112, 0 },
        { "L-XP(H)", 2, 0, 116, 0 },
        { "end", 0, 0, 0, 0 },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "MonLvl", "MonLvl", "MonLvl", pTbl, 120, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_1402BDC80*)&tResult, (Array_1402BDC80*)&tRows);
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
            D2TxtRowVector_MoveFrom((Array_1402BDC80*)pTarget, (Array_1402BDC80*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
}
