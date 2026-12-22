// iblis: std:c++17
#include <new>
#include "D2Assert.h"

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* aSlots10[2];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140069240 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240

struct Element_140264960 { int aData[3]; };

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140264960
{
    Element_140264960* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// The names of the table's records and the map from name to record.
struct LinkTable_140264960
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140069240 tMap;                     // 0x18
};

struct D2DataTablesStrc
{
    char unk0x00[0x1320];
    Array_140264960 tRecords_1320;      // 0x1320
    LinkTable_140264960* pLinkTable_1338;    // 0x1338
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline void FreeMemory(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

inline void CopyRange(Element_140264960* pBegin, Element_140264960* pEnd, Element_140264960* pDest)
{
    for (; pBegin != pEnd; ++pBegin, ++pDest)
        new (pDest) Element_140264960((Element_140264960&&)*pBegin);
}

// Gives back the storage the array does not use.
__forceinline void Shrink(Array_140264960* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        if (pThis->nSize)
        {
            unsigned long long nCount = pThis->nSize;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            // non-original: the slot is read into a local first, which is the order the original loads it in
            auto pfnAlloc = pAllocator->pVtbl->Alloc;
            Element_140264960* pNew = (Element_140264960*)pfnAlloc(pAllocator, nCount * sizeof(Element_140264960), 16);
            CopyRange(pThis->pData, pThis->pData + pThis->nSize, pNew);
            if (!pThis->bNotOwned)
                FreeMemory(pThis->pData);
            pThis->pData = pNew;
            pThis->bNotOwned = 0;
            pThis->nCapacity = pThis->nSize;
        }
        else
        {
            if (!pThis->bNotOwned)
                FreeMemory(pThis->pData);
            pThis->pData = nullptr;
            pThis->nCapacity = 0;
        }
    }
}

inline void FreeLinkTable(LinkTable_140264960* pLinkTable)
{
    if (pLinkTable)
    {
        sub_00000001407D0100();
        sub_0000000140069240(&pLinkTable->tMap);
        if (!pLinkTable->bNotOwned)
        {
            FreeMemory(pLinkTable->pData);
            pLinkTable->pData = nullptr;
        }
        g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100, pLinkTable);
    }
}

// Unloads one of the version's data tables: empties its record array, gives the storage back and frees its link table.
// 0x0000000140264960
void sub_0000000140264960(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    pDataTables->tRecords_1320.nSize = 0;
    Shrink(&pDataTables->tRecords_1320);
    FreeLinkTable(pDataTables->pLinkTable_1338);
}
