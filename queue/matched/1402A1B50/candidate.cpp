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

struct Array_14029C950;
void D2TxtRowVector_MoveFrom(Array_14029C950* pThis, Array_14029C950* pOther);   // 0x000000014029C950

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141729590

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables
{
    unsigned char pad0x0[0x18F8];
    D2TxtRowVector tTable;   // +0x18F8
};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

// 0x00000001402A1B50
void DATATBLS_LoadLvlMazeTxt(unsigned char nDataSet)
{
    D2BinFieldStrc pTbl[] =
    {
        { "Level", 2, 0, 0x00, nullptr },
        { "Rooms", 2, 0, 0x04, nullptr },
        { "Rooms(N)", 2, 0, 0x08, nullptr },
        { "Rooms(H)", 2, 0, 0x0C, nullptr },
        { "SizeX", 2, 0, 0x10, nullptr },
        { "SizeY", 2, 0, 0x14, nullptr },
        { "Merge", 2, 0, 0x18, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "LvlMaze", "LvlMaze", "LvlMaze", pTbl, 0x1C, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_14029C950*)&tResult, (Array_14029C950*)&tRows);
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
            D2TxtRowVector_MoveFrom((Array_14029C950*)pTarget, (Array_14029C950*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
}
