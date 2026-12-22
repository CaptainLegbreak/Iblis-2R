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
struct Array_1402A2770
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    T* begin() { return pData; }
    T* end() { return pData + nSize; }
};

struct Owner;
struct Owner_1402E8DD0;
void sub_00000001402E8DD0(Owner_1402E8DD0* owner);   // 0x00000001402E8DD0

// One cached image: a size and the memory from the global heap.
struct Image_1402A2770
{
    char unk0x00[0x18];
    unsigned long long nSize;               // 0x18
    void* pData;                            // 0x20
};

struct Sprite_1402A2770
{
    char unk0x00[0x1C];
    int nDirections;                        // 0x1C
};

struct Element_1402A4000
{
    char unk0x00[0x158];
    Sprite_1402A2770* pSprite;              // 0x158
    Image_1402A2770 aFirst[4];              // 0x160
    Image_1402A2770 aSecond[4];             // 0x200
    Image_1402A2770 tThird;                 // 0x2A0
    Image_1402A2770 tFourth;                // 0x2C8
};
struct Array_1402A4000;
void sub_00000001402A4000(Array_1402A4000* pThis, Element_1402A4000* pDest);   // 0x00000001402A4000
inline void MoveOut(Array_1402A2770<Element_1402A4000>* pThis, Element_1402A4000* pDest) { sub_00000001402A4000(reinterpret_cast<Array_1402A4000*>(pThis), pDest); }
struct PointerArray_000000014008DEC0;
void sub_000000014008DEC0(PointerArray_000000014008DEC0* pArray, void** pDest);   // 0x000000014008DEC0
inline void MoveOut(Array_1402A2770<void*>* pThis, void** pDest) { sub_000000014008DEC0(reinterpret_cast<PointerArray_000000014008DEC0*>(pThis), pDest); }
struct Array;
void sub_00000001402A3B10(Array* self);   // 0x00000001402A3B10

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.

struct D2DataTablesStrc
{
    char unk0x0[0x1910];
    Array_1402A2770<Element_1402A4000> tRecords_1910; // 0x1910
    Array_1402A2770<void*> tRecords_1928; // 0x1928
    char unk0x1940[0x30];
    Array_1402A2770<Owner*> tRecords_1970;               // 0x1970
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
__forceinline void Shrink(Array_1402A2770<T>* pThis)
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

inline void FreeImage(Image_1402A2770* pImage)
{
    if (pImage->pData)
    {
        sub_00000001407D0100();
        void* pData = pImage->pData;
        if (pData)
            g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100, pData);
    }
    pImage->nSize = 0;
    pImage->pData = nullptr;
}

// Unloads a data table whose records hold sprites: releases every sprite reference and the cached images of its
// directions, then empties the arrays and gives their storage back.
// 0x00000001402A2770
void sub_00000001402A2770(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    Owner** pItem = pDataTables->tRecords_1970.pData;
    for (Owner** pEnd = pItem + pDataTables->tRecords_1970.nSize; pItem != pEnd; ++pItem)
        sub_00000001402E8DD0((Owner_1402E8DD0*)(reinterpret_cast<Owner*>(pItem)));
    pDataTables->tRecords_1970.nSize = 0;
    sub_00000001402A3B10(reinterpret_cast<Array*>(&pDataTables->tRecords_1970));
    for (Element_1402A4000& t : pDataTables->tRecords_1910)
    {
        if (t.pSprite)
        {
            for (int i = 0; i < t.pSprite->nDirections; ++i)
            {
                FreeImage(&t.aSecond[i]);
                FreeImage(&t.aFirst[i]);
            }
            FreeImage(&t.tThird);
            FreeImage(&t.tFourth);
            sub_00000001402E8DD0((Owner_1402E8DD0*)(reinterpret_cast<Owner*>(&t.pSprite)));
        }
    }
    pDataTables->tRecords_1910.nSize = 0;
    Shrink(&pDataTables->tRecords_1910);
    pDataTables->tRecords_1928.nSize = 0;
    Shrink(&pDataTables->tRecords_1928);
}
