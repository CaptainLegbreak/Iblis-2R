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
struct Array_140214BE0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Element_1402210E0 { char aData[0x1C0]; };
struct Array_1402210E0;
void sub_00000001402210E0(Array_1402210E0* pThis, Element_1402210E0* pDest);   // 0x00000001402210E0
inline void MoveOut(Array_140214BE0<Element_1402210E0>* pThis, Element_1402210E0* pDest) { sub_00000001402210E0(reinterpret_cast<Array_1402210E0*>(pThis), pDest); }
struct WideBuffer_140220FD0;
void sub_0000000140220FD0(WideBuffer_140220FD0* pThis, unsigned short* pDest);   // 0x0000000140220FD0
inline void MoveOut(Array_140214BE0<unsigned short>* pThis, unsigned short* pDest) { sub_0000000140220FD0(reinterpret_cast<WideBuffer_140220FD0*>(pThis), pDest); }
struct ByteArray_00000001400E81B0;
void sub_0000000140206E50(ByteArray_00000001400E81B0* self);   // 0x0000000140206E50

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140063F50 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50

// The names of a table's records and the map from name to record.
struct LinkTable_140214BE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140063F50 tMap;                     // 0x18
};

struct D2DataTablesStrc
{
    char unk0x0[0x258];
    LinkTable_140214BE0* pLinkTable_258;              // 0x258
    Array_140214BE0<int> tRecords_260;                // 0x260
    char unk0x278[0x1348];
    Array_140214BE0<Element_1402210E0> tRecords_15C0; // 0x15C0
    char unk0x15D8[0x18];
    Array_140214BE0<unsigned short> tRecords_15F0;    // 0x15F0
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
__forceinline void Shrink(Array_140214BE0<T>* pThis)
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

// The same for an array the compiler knows to be empty.
template <class T>
__forceinline void ShrinkEmpty(Array_140214BE0<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        FreeMemory(pThis->pData);
        pThis->pData = nullptr;
        pThis->nCapacity = 0;
    }
}

inline void FreeLinkTable(LinkTable_140214BE0* pLinkTable)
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
// 0x0000000140214BE0
void sub_0000000140214BE0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    FreeLinkTable(pDataTables->pLinkTable_258);
    pDataTables->tRecords_15C0.nSize = 0;
    Shrink(&pDataTables->tRecords_15C0);
    pDataTables->tRecords_15F0.nSize = 0;
    Shrink(&pDataTables->tRecords_15F0);
    pDataTables->tRecords_260.nSize = 0;
    sub_0000000140206E50(reinterpret_cast<ByteArray_00000001400E81B0*>(&pDataTables->tRecords_260));
}
