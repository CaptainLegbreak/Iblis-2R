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

extern void* gpRowFunctorVTable[];   // 0x000000014163BE80

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60
// iblis: differs the callback is passed by value, which is a pointer to it; the texts and the field table under their real types

struct D2DataTables {char prefix[0x11C8];void*bookLink;char gap[0x1670-0x11D0];D2TxtRowVector tTable;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

unsigned short sub_00000001401F88B0(const char* szName); // 0x00000001401F88B0
// 0x000000014021A550
void DATATBLS_LoadBooksTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "name", 24, 0, 0x00, reinterpret_cast<void*>(sub_00000001401F88B0) },
        { "scrollspellcode", 9, 0, 0x18, nullptr },
        { "bookspellcode", 9, 0, 0x1C, nullptr },
        { "pSpell", 2, 0, 0x04, nullptr },
        { "scrollskill", 21, 0, 0x08, &pDataTables->bookLink },
        { "bookskill", 21, 0, 0x0C, &pDataTables->bookLink },
        { "spellicon", 4, 0, 0x02, nullptr },
        { "basecost", 2, 0, 0x10, nullptr },
        { "costpercharge", 2, 0, 0x14, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "books", "books", "books", pTbl, 32, &tCallback);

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
}
