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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A growable array; the top bit of the capacity word marks storage it does not own.
template <class T>
struct Array_14025BAE0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Element_140267FC0 { char aData[0x1C0]; };
struct Array_140267FC0;
void sub_0000000140267FC0(Array_140267FC0* pThis, Element_140267FC0* pDest);   // 0x0000000140267FC0
inline void MoveOut(Array_14025BAE0<Element_140267FC0>* pThis, Element_140267FC0* pDest) { sub_0000000140267FC0(reinterpret_cast<Array_140267FC0*>(pThis), pDest); }
struct WideBuffer_140267EB0;
void sub_0000000140267EB0(WideBuffer_140267EB0* pThis, unsigned short* pDest);   // 0x0000000140267EB0
inline void MoveOut(Array_14025BAE0<unsigned short>* pThis, unsigned short* pDest) { sub_0000000140267EB0(reinterpret_cast<WideBuffer_140267EB0*>(pThis), pDest); }
struct ByteArray_0000000140104860;
void sub_000000014024C1A0(ByteArray_0000000140104860* self);   // 0x000000014024C1A0

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140069240 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240

// The names of a table's records and the map from name to record.
struct LinkTable_14025BAE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140069240 tMap;                     // 0x18
};

struct D2DataTablesStrc
{
    char unk0x0[0x258];
    LinkTable_14025BAE0* pLinkTable_258;              // 0x258
    Array_14025BAE0<int> tRecords_260;                // 0x260
    char unk0x278[0x1348];
    Array_14025BAE0<Element_140267FC0> tRecords_15C0; // 0x15C0
    char unk0x15D8[0x18];
    Array_14025BAE0<unsigned short> tRecords_15F0;    // 0x15F0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline void FreeMemory(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

// Gives back the storage an array does not use; the function that moves the elements out also frees the old storage.
template <class T>
__forceinline void Shrink(Array_14025BAE0<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        if (pThis->nSize)
        {
            unsigned long long nCount = pThis->nSize;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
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

// The same for an array the compiler knows to be empty.
template <class T>
__forceinline void ShrinkEmpty(Array_14025BAE0<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        FreeMemory(pThis->pData);
        pThis->pData = nullptr;
        pThis->nCapacity = 0;
    }
}

inline void FreeLinkTable(LinkTable_14025BAE0* pLinkTable)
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

// Unloads some of the version's data tables: empties their arrays, gives the storage back and frees their link tables.
// 0x000000014025BAE0
void sub_000000014025BAE0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    FreeLinkTable(pDataTables->pLinkTable_258);
    pDataTables->tRecords_15C0.nSize = 0;
    Shrink(&pDataTables->tRecords_15C0);
    pDataTables->tRecords_15F0.nSize = 0;
    Shrink(&pDataTables->tRecords_15F0);
    pDataTables->tRecords_260.nSize = 0;
    sub_000000014024C1A0(reinterpret_cast<ByteArray_0000000140104860*>(&pDataTables->tRecords_260));
}
