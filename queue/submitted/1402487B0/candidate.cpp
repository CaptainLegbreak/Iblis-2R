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
struct Array_1402487B0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Array;
void sub_000000014024BFE0(Array* self);   // 0x000000014024BFE0
struct Array;
void sub_000000014024BC00(Array* self);   // 0x000000014024BC00
struct Element_14024D110 { int anData[17]; };
struct Array_14024D110 { void MoveTo(Element_14024D110* pTarget); };   // 0x000000014024D110
inline void MoveOut(Array_1402487B0<Element_14024D110>* pThis, Element_14024D110* pDest) { reinterpret_cast<Array_14024D110*>(pThis)->MoveTo(pDest); }

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140069240 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240

// The names of a table's records and the map from name to record.
struct LinkTable_1402487B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140069240 tMap;                     // 0x18
};

struct D2DataTablesStrc
{
    char unk0x0[0x2C8];
    Array_1402487B0<Element_14024D110> tRecords_2C8;  // 0x2C8
    LinkTable_1402487B0* pLinkTable_2E0;              // 0x2E0
    Array_1402487B0<int> tRecords_2E8;                // 0x2E8
    char aData_300[0x158];                  // 0x300
    Array_1402487B0<int> tRecords_458;                // 0x458
    Array_1402487B0<int> tRecords_470;                // 0x470
    Array_1402487B0<int> tRecords_488;                // 0x488
    Array_1402487B0<int> tRecords_4A0;                // 0x4A0
    char unk0x4B8[0x18];
    Array_1402487B0<int> tRecords_4D0;                // 0x4D0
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
__forceinline void Shrink(Array_1402487B0<T>* pThis)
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
__forceinline void ShrinkEmpty(Array_1402487B0<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        FreeMemory(pThis->pData);
        pThis->pData = nullptr;
        pThis->nCapacity = 0;
    }
}

inline void FreeLinkTable(LinkTable_1402487B0* pLinkTable)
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
// 0x00000001402487B0
void sub_00000001402487B0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    pDataTables->tRecords_2E8.nSize = 0;
    sub_000000014024BFE0(reinterpret_cast<Array*>(&pDataTables->tRecords_2E8));
    pDataTables->tRecords_458.nSize = 0;
    sub_000000014024BC00(reinterpret_cast<Array*>(&pDataTables->tRecords_458));
    pDataTables->tRecords_470.nSize = 0;
    sub_000000014024BC00(reinterpret_cast<Array*>(&pDataTables->tRecords_470));
    pDataTables->tRecords_488.nSize = 0;
    sub_000000014024BC00(reinterpret_cast<Array*>(&pDataTables->tRecords_488));
    pDataTables->tRecords_4A0.nSize = 0;
    sub_000000014024BC00(reinterpret_cast<Array*>(&pDataTables->tRecords_4A0));
    pDataTables->tRecords_4D0.nSize = 0;
    sub_000000014024BC00(reinterpret_cast<Array*>(&pDataTables->tRecords_4D0));
    memset(pDataTables->aData_300, 0, sizeof(pDataTables->aData_300));
    pDataTables->tRecords_2C8.nSize = 0;
    Shrink(&pDataTables->tRecords_2C8);
    FreeLinkTable(pDataTables->pLinkTable_2E0);
}
