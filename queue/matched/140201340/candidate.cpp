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
struct Array_140201340
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Array;
void sub_00000001402068B0(Array* self);   // 0x00000001402068B0
struct ByteArray_00000001400E81B0;
void sub_0000000140206E50(ByteArray_00000001400E81B0* self);   // 0x0000000140206E50
struct Element_1402077C0 { char aData[0x2EC]; };
struct Array_1402077C0;
void sub_00000001402077C0(Array_1402077C0* pThis, Element_1402077C0* pDest);   // 0x00000001402077C0
inline void MoveOut(Array_140201340<Element_1402077C0>* pThis, Element_1402077C0* pDest) { sub_00000001402077C0(reinterpret_cast<Array_1402077C0*>(pThis), pDest); }
struct Element_140207AA0 { char aData[0x12C]; };
struct Array_140207AA0;
void sub_0000000140207AA0(Array_140207AA0* pThis, Element_140207AA0* pDest);   // 0x0000000140207AA0
inline void MoveOut(Array_140201340<Element_140207AA0>* pThis, Element_140207AA0* pDest) { sub_0000000140207AA0(reinterpret_cast<Array_140207AA0*>(pThis), pDest); }

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140063F50 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50

// The names of a table's records and the map from name to record.
struct LinkTable_140201340
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140063F50 tMap;                     // 0x18
};

struct D2DataTablesStrc
{
    char unk0x0[0x138];
    Array_140201340<int> tRecords_138;                // 0x138
    Array_140201340<int> tRecords_150;                // 0x150
    char unk0x168[0x1028];
    Array_140201340<Element_140207AA0> tRecords_11C8; // 0x11C8
    LinkTable_140201340* pLinkTable_11E0;             // 0x11E0
    Array_140201340<Element_1402077C0> tRecords_11E8; // 0x11E8
    LinkTable_140201340* pLinkTable_1200;             // 0x1200
    Array_140201340<int> tRecords_1208;               // 0x1208
    int n1220;                              // 0x1220
    char unk0x1224[0x4];
    Array_140201340<int> tRecords_1228;               // 0x1228
    Array_140201340<int> tRecords_1240;               // 0x1240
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
__forceinline void Shrink(Array_140201340<T>* pThis)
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
__forceinline void ShrinkEmpty(Array_140201340<T>* pThis)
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

inline void FreeLinkTable(LinkTable_140201340* pLinkTable)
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
// 0x0000000140201340
void sub_0000000140201340(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    pDataTables->tRecords_1208.nSize = 0;
    ShrinkEmpty(&pDataTables->tRecords_1208);
    pDataTables->tRecords_1228.nSize = 0;
    sub_00000001402068B0(reinterpret_cast<Array*>(&pDataTables->tRecords_1228));
    pDataTables->n1220 = 0;
    pDataTables->tRecords_1240.nSize = 0;
    sub_00000001402068B0(reinterpret_cast<Array*>(&pDataTables->tRecords_1240));
    pDataTables->tRecords_138.nSize = 0;
    sub_0000000140206E50(reinterpret_cast<ByteArray_00000001400E81B0*>(&pDataTables->tRecords_138));
    pDataTables->tRecords_150.nSize = 0;
    sub_0000000140206E50(reinterpret_cast<ByteArray_00000001400E81B0*>(&pDataTables->tRecords_150));
    pDataTables->tRecords_11E8.nSize = 0;
    Shrink(&pDataTables->tRecords_11E8);
    FreeLinkTable(pDataTables->pLinkTable_1200);
    pDataTables->tRecords_11C8.nSize = 0;
    Shrink(&pDataTables->tRecords_11C8);
    FreeLinkTable(pDataTables->pLinkTable_11E0);
}
