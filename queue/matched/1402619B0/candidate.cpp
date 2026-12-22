#include "D2Assert.h"
using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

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

// Actual32B typed schema from complete supported modern loader source.
struct D2BinFieldStrc{const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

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

struct Array_14024D1A0;
void D2TxtRowVector_MoveFrom(Array_14024D1A0* pThis, Array_14024D1A0* pOther);   // 0x000000014024D1A0

// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141725F70

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables
{
    unsigned char pad0x0[0x16C0];
    D2TxtRowVector tTable;   // +0x16C0
};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}


// 0x00000001402619B0
void DATATBLS_LoadItemRatioTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "Version", 3, 0, 0x40, nullptr },
        { "Uber", 4, 0, 0x42, nullptr },
        { "Class Specific", 4, 0, 0x43, nullptr },
        { "Unique", 2, 0, 0x00, nullptr },
        { "UniqueDivisor", 2, 0, 0x04, nullptr },
        { "UniqueMin", 2, 0, 0x08, nullptr },
        { "Rare", 2, 0, 0x0C, nullptr },
        { "RareDivisor", 2, 0, 0x10, nullptr },
        { "RareMin", 2, 0, 0x14, nullptr },
        { "Set", 2, 0, 0x18, nullptr },
        { "SetDivisor", 2, 0, 0x1C, nullptr },
        { "SetMin", 2, 0, 0x20, nullptr },
        { "Magic", 2, 0, 0x24, nullptr },
        { "MagicDivisor", 2, 0, 0x28, nullptr },
        { "MagicMin", 2, 0, 0x2C, nullptr },
        { "HiQuality", 2, 0, 0x30, nullptr },
        { "HiQualityDivisor", 2, 0, 0x34, nullptr },
        { "Normal", 2, 0, 0x38, nullptr },
        { "NormalDivisor", 2, 0, 0x3C, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable,&tRows);
        DATATBLS_CompileTxt(nDataSet, "itemratio", "itemratio", "itemratio", pTbl, 0x44, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_14024D1A0*)&tResult, (Array_14024D1A0*)&tRows);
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
            D2TxtRowVector_MoveFrom((Array_14024D1A0*)pTarget, (Array_14024D1A0*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
}


