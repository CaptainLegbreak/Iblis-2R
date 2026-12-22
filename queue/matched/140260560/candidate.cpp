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

struct Array_140267C40;
void D2TxtRowVector_MoveFrom(Array_140267C40* pThis, Array_140267C40* pOther);   // 0x0000000140267C40

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x00000001417280E8

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables
{
    unsigned char pad0x0[0x1660];
    D2TxtRowVector tTable;   // +0x1660
};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}
void sub_000000014025BE40(unsigned char version, const char* text, void* out, int row);   // 0x000000014025BE40

// 0x0000000140260560
void DATATBLS_LoadQualityItemsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "mod1code", 28, 0, 0x0C, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "mod2code", 28, 0, 0x1C, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "mod1param", 2, 0, 0x10, nullptr },
        { "mod1min", 2, 0, 0x14, nullptr },
        { "mod1max", 2, 0, 0x18, nullptr },
        { "mod2param", 2, 0, 0x20, nullptr },
        { "mod2min", 2, 0, 0x24, nullptr },
        { "mod2max", 2, 0, 0x28, nullptr },
        { "armor", 4, 0, 0x00, nullptr },
        { "weapon", 4, 0, 0x01, nullptr },
        { "shield", 4, 0, 0x02, nullptr },
        { "scepter", 4, 0, 0x03, nullptr },
        { "wand", 4, 0, 0x04, nullptr },
        { "staff", 4, 0, 0x05, nullptr },
        { "bow", 4, 0, 0x06, nullptr },
        { "boots", 4, 0, 0x07, nullptr },
        { "gloves", 4, 0, 0x08, nullptr },
        { "belt", 4, 0, 0x09, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "qualityitems", "qualityitems", "qualityitems", pTbl, 0x2C, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_140267C40*)&tResult, (Array_140267C40*)&tRows);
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
            D2TxtRowVector_MoveFrom((Array_140267C40*)pTarget, (Array_140267C40*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
}
