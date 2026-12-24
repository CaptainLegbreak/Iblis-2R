// iblis: std:c++17
#include <string.h>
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A growable array; the top bit of the capacity word marks storage it does not own.
template <class T>
struct Array_14026A250
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Element_140276650 { char aData[0x1FC]; };
struct Array_140276650;
void sub_0000000140276650(Array_140276650* pThis, Element_140276650* pDest);   // 0x0000000140276650
inline void MoveOut(Array_14026A250<Element_140276650>* pThis, Element_140276650* pDest) { sub_0000000140276650(reinterpret_cast<Array_140276650*>(pThis), pDest); }

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140063F50 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50

// The names of a table's records and the map from name to record.
struct LinkTable_14026A250
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140063F50 tMap;                     // 0x18
};

struct D2DataTablesStrc
{
    char unk0x0[0xF58];
    Array_14026A250<Element_140276650> tRecords_F90;  // 0xF90
    LinkTable_14026A250* pLinkTable_FA8;              // 0xFA8
    char unk0xFB0[0xE8];
    Array_14026A250<int> tRecords_1098;               // 0x1098
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

inline void FreeMemory(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

// Gives back the storage an array does not use; the function that moves the elements out also frees the old storage.
template <class T>
__forceinline void Shrink(Array_14026A250<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        if (pThis->nSize)
        {
            unsigned long long nCount = pThis->nSize;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            // non-original: the slot is read into a local first, which is the order the original loads it in
            auto pfnAlloc = pAllocator->pVtbl->Alloc;
            T* pNew = (T*)pfnAlloc(pAllocator, nCount * sizeof(T), 16);
            MoveOut(pThis, pNew);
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

template <class T>
inline void CopyRange(T* pBegin, T* pEnd, T* pDest)
{
    for (; pBegin != pEnd; ++pBegin, ++pDest)
        *pDest = *pBegin;
}

// The same with the element copy inlined (the array is empty here, so the compiler drops that branch).
template <class T>
__forceinline void ShrinkEmpty(Array_14026A250<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        if (pThis->nSize)
        {
            unsigned long long nCount = pThis->nSize;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            auto pfnAlloc = pAllocator->pVtbl->Alloc;
            T* pNew = (T*)pfnAlloc(pAllocator, nCount * sizeof(T), 16);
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

inline void FreeLinkTable(LinkTable_14026A250* pLinkTable)
{
    if (pLinkTable)
    {
        sub_000000014075F1C0();
        sub_0000000140063F50(&pLinkTable->tMap);
        if (!pLinkTable->bNotOwned)
        {
            FreeMemory(pLinkTable->pData);
            pLinkTable->pData = nullptr;
        }
        g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0, pLinkTable);
    }
}

// Unloads some of the version's data tables: empties their arrays, gives the storage back and frees their link tables.
// 0x000000014026A250
void sub_000000014026A250(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    pDataTables->tRecords_F90.nSize = 0;
    Shrink(&pDataTables->tRecords_F90);
    FreeLinkTable(pDataTables->pLinkTable_FA8);
    pDataTables->tRecords_1098.nSize = 0;
    ShrinkEmpty(&pDataTables->tRecords_1098);
}
