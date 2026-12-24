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
struct Array_14025AA20
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    T* begin() { return pData; }
    T* end() { return pData + nSize; }
};

struct Owner;
struct Owner_1402A0FC0;
void sub_00000001402A0FC0(Owner_1402A0FC0* owner);   // 0x00000001402A0FC0

// One cached image: a size and the memory from the global heap.
struct Image_14025AA20
{
    char unk0x00[0x18];
    unsigned long long nSize;               // 0x18
    void* pData;                            // 0x20
};

struct Sprite_14025AA20
{
    char unk0x00[0x1C];
    int nDirections;                        // 0x1C
};

struct Element_14025C2B0
{
    char unk0x00[0x158];
    Sprite_14025AA20* pSprite;              // 0x158
    Image_14025AA20 aFirst[4];              // 0x160
    Image_14025AA20 aSecond[4];             // 0x200
    Image_14025AA20 tThird;                 // 0x2A0
    Image_14025AA20 tFourth;                // 0x2C8
};
struct Array_14025C2B0;
void sub_000000014025C2B0(Array_14025C2B0* pThis, Element_14025C2B0* pDest);   // 0x000000014025C2B0
inline void MoveOut(Array_14025AA20<Element_14025C2B0>* pThis, Element_14025C2B0* pDest) { sub_000000014025C2B0(reinterpret_cast<Array_14025C2B0*>(pThis), pDest); }
struct PointerArray_00000001400F2350;
void sub_00000001400F2350(PointerArray_00000001400F2350* pArray, void** pDest);   // 0x00000001400F2350
inline void MoveOut(Array_14025AA20<void*>* pThis, void** pDest) { sub_00000001400F2350(reinterpret_cast<PointerArray_00000001400F2350*>(pThis), pDest); }
struct Array;
void sub_000000014025BDC0(Array* self);   // 0x000000014025BDC0

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs reviewed explicit allocator vtable view.

struct D2DataTablesStrc
{
    char unk0x0[0x18D8];
    Array_14025AA20<Element_14025C2B0> tRecords_1910; // 0x1910
    Array_14025AA20<void*> tRecords_1928; // 0x1928
    char unk0x1940[0x30];
    Array_14025AA20<Owner*> tRecords_1970;               // 0x1970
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
__forceinline void Shrink(Array_14025AA20<T>* pThis)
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

inline void FreeImage(Image_14025AA20* pImage)
{
    if (pImage->pData)
    {
        sub_000000014075F1C0();
        void* pData = pImage->pData;
        if (pData)
            g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0, pData);
    }
    pImage->nSize = 0;
    pImage->pData = nullptr;
}

// Unloads a data table whose records hold sprites: releases every sprite reference and the cached images of its
// directions, then empties the arrays and gives their storage back.
// 0x000000014025AA20
void sub_000000014025AA20(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    Owner** pItem = pDataTables->tRecords_1970.pData;
    for (Owner** pEnd = pItem + pDataTables->tRecords_1970.nSize; pItem != pEnd; ++pItem)
        sub_00000001402A0FC0((Owner_1402A0FC0*)(reinterpret_cast<Owner*>(pItem)));
    pDataTables->tRecords_1970.nSize = 0;
    sub_000000014025BDC0(reinterpret_cast<Array*>(&pDataTables->tRecords_1970));
    for (Element_14025C2B0& t : pDataTables->tRecords_1910)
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
            sub_00000001402A0FC0((Owner_1402A0FC0*)(reinterpret_cast<Owner*>(&t.pSprite)));
        }
    }
    pDataTables->tRecords_1910.nSize = 0;
    Shrink(&pDataTables->tRecords_1910);
    pDataTables->tRecords_1928.nSize = 0;
    Shrink(&pDataTables->tRecords_1928);
}
