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

struct Array_140220930;
void D2TxtRowVector_MoveFrom(Array_140220930* pThis, Array_140220930* pOther);   // 0x0000000140220930

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x00000001416400A0

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60
// iblis: differs the same parameters, under the types this unit uses

struct D2DataTables {char prefix[0x1400];void*typeLink;char gap[0x1440 - 0x1408];void*modLink;D2TxtRowVector tTable;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

struct Table_0000000140761F90;
Table_0000000140761F90* sub_0000000140761F90();   // 0x0000000140761F90
void sub_0000000140274D70(D2TxtRowVector*,Size); // 0x0000000140274D70
// iblis: differs same actual24B scalar vector physical view as canonical Array, full32B row resize role retained.
// 0x000000014026C030
void DATATBLS_LoadMonUModTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "uniquemod", 17, 0, 0x00, &pDataTables->modLink },
        { "version", 3, 0, 0x04, nullptr },
        { "enabled", 4, 0, 0x06, nullptr },
        { "xfer", 4, 0, 0x07, nullptr },
        { "champion", 4, 0, 0x08, nullptr },
        { "fpick", 4, 0, 0x09, nullptr },
        { "exclude1", 22, 0, 0x0A, &pDataTables->typeLink },
        { "exclude2", 22, 0, 0x0C, &pDataTables->typeLink },
        { "cpick", 3, 0, 0x0E, nullptr },
        { "cpick (N)", 3, 0, 0x10, nullptr },
        { "cpick (H)", 3, 0, 0x12, nullptr },
        { "upick", 3, 0, 0x14, nullptr },
        { "upick (N)", 3, 0, 0x16, nullptr },
        { "upick (H)", 3, 0, 0x18, nullptr },
        { "constants", 2, 0, 0x1C, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };
    pDataTables->modLink=((void*)sub_0000000140761F90());

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "monumod", "monumod", "monumod", pTbl, 32, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_140220930*)&tResult, (Array_140220930*)&tRows);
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
            D2TxtRowVector_MoveFrom((Array_140220930*)pTarget, (Array_140220930*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
    if(pDataTables->tTable.nSize>256)sub_0000000140274D70(&pDataTables->tTable,256);
}
