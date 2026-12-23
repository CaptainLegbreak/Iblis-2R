// Loads objpreset: for each act, the object class of each preset index.
#include <cstring>
#include <new>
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

// The row callback, passed by value: DATATBLS_CompileTxt destroys it.
struct Function_1402492B0 {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 __forceinline Function_1402492B0(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
 Function_1402492B0(const Function_1402492B0& tOther);
 ~Function_1402492B0();
};

extern void* gpObjPresetRowFunctorVTable[];   // 0x0000000141728298

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, Function_1402492B0 tCallback); // 0x00000001402492B0

// One objpreset row.
struct Element_140268570
{
    int nIndex;                             // 0x00
    int nAct;                               // 0x04
    int nObjectClass;                       // 0x08
};
// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140268570
{
    Element_140268570* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    Array_140268570() {}
    Array_140268570(Array_140268570&& tOther);   // 0x0000000140268570
};

struct Item_1402EC290
{
    int n00;                                // 0x00
};
// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1402EC290
{
    Item_1402EC290* pFirst;                 // 0x00
    Item_1402EC290* pAssign;                // 0x08
    Item_1402EC290* pLast;                  // 0x10
};
struct Vector_1402EC290
{
    Item_1402EC290* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1402EC290 InsertGap(Item_1402EC290* pWhere, unsigned long long nCount);   // 0x00000001402EC290

    __forceinline Item_1402EC290* End() { return pData + nSize; }
    __forceinline void Erase(Item_1402EC290* pFirst, Item_1402EC290* pLast)
    {
        if (pFirst != pLast)
        {
            long long nMove = End() - pLast;
            memcpy(pFirst, pLast, nMove * sizeof(Item_1402EC290));
            nSize = pFirst + nMove - pData;
        }
    }
    __forceinline void Resize(unsigned long long nCount)
    {
        if (nCount < nSize)
            Erase(pData + nCount, End());
        else if (nCount > nSize)
        {
            Gap_1402EC290 tGap = InsertGap(End(), nCount - nSize);
            int* p = &tGap.pFirst->n00;
            int* const pAssign = &tGap.pAssign->n00;
            for (long long n = pAssign - p; n > 0; --n)
                *p++ = 0;
            int* const pLast = &tGap.pLast->n00;
            for (int* q = pAssign; q != pLast; ++q)
                *q = 0;
        }
    }
};
// The preset objects of one act.
struct ActPresets_1402E7350
{
    Vector_1402EC290 tObjectClasses;        // 0x00
    char unk0x18[0x270 - 0x18];
};
struct ActVector_1402EBE30
{
    ActPresets_1402E7350* pData;            // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_00000001402EBE30(ActVector_1402EBE30* pThis, unsigned long long nCount);   // 0x00000001402EBE30

struct D2DataTables
{
    char unk0x0[0x2C0];
    void* pObjectsLink;                     // 0x2C0
    char unk0x2C8[0x1AA8 - 0x2C8];
    ActVector_1402EBE30 tObjPresets;        // 0x1AA8
};
struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

// 0x00000001402E7350
void sub_00000001402E7350(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "Index", 8, 0, 0x00, nullptr },
        { "Act", 8, 0, 0x04, nullptr },
        { "ObjectClass", 21, 0, 0x08, &pDataTables->pObjectsLink },
        { "end", 0, 0, 0x00, nullptr },
    };

    Array_140268570 tResult;
    {
        D2TxtRowVector tRows;
        DATATBLS_CompileTxt(nDataSet, "objpreset", "objpreset", "objpreset", pTbl, 0xC, Function_1402492B0(gpObjPresetRowFunctorVTable, &tRows));
        new (&tResult) Array_140268570(static_cast<Array_140268570&&>(*reinterpret_cast<Array_140268570*>(&tRows)));
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
        }
    }

    ActVector_1402EBE30* pPresets = &pDataTables->tObjPresets;
    for (Element_140268570* pRow = tResult.pData, *pEnd = tResult.pData + tResult.nSize; pRow != pEnd; ++pRow)
    {
        unsigned int nAct = --pRow->nAct;
        if (nAct >= pPresets->nSize)
            sub_00000001402EBE30(pPresets, nAct + 1);
        Vector_1402EC290& tClasses = pPresets->pData[(unsigned int)pRow->nAct].tObjectClasses;
        if ((unsigned int)pRow->nIndex >= tClasses.nSize)
            tClasses.Resize((unsigned int)(pRow->nIndex + 1));
        tClasses.pData[(unsigned int)pRow->nIndex].n00 = pRow->nObjectClass;
    }

    if (!(tResult.nCapacity & 0x8000000000000000))
    {
        IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
        pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
    }
}
