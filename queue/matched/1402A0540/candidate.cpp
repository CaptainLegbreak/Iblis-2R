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
struct Array_1402A0540
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct Element_1402A4920 { char aData[0x9C]; };
struct Array_1402A4920;
void sub_00000001402A4920(Array_1402A4920* pThis, Element_1402A4920* pDest);   // 0x00000001402A4920
inline void MoveOut(Array_1402A0540<Element_1402A4920>* pThis, Element_1402A4920* pDest) { sub_00000001402A4920(reinterpret_cast<Array_1402A4920*>(pThis), pDest); }

struct D2DataTablesStrc
{
    char unk0x0[0x14C0];
    Array_1402A0540<Element_1402A4920> tRecords_14C0; // 0x14C0
    char unk0x14D8[0x408];
    Array_1402A0540<int> tRecords_18E0;               // 0x18E0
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
__forceinline void Shrink(Array_1402A0540<T>* pThis)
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

template <class T>
inline void CopyRange(T* pBegin, T* pEnd, T* pDest)
{
    for (; pBegin != pEnd; ++pBegin, ++pDest)
        *pDest = *pBegin;
}

// The same with the element copy inlined (the array is empty here, so the compiler drops that branch).
template <class T>
__forceinline void ShrinkEmpty(Array_1402A0540<T>* pThis)
{
    if (pThis->nSize < pThis->nCapacity && !pThis->bNotOwned)
    {
        if (pThis->nSize)
        {
            unsigned long long nCount = pThis->nSize;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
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

// Unloads some of the version's data tables: empties their arrays, gives the storage back and frees their link tables.
// 0x00000001402A0540
void sub_00000001402A0540(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    pDataTables->tRecords_14C0.nSize = 0;
    Shrink(&pDataTables->tRecords_14C0);
    pDataTables->tRecords_18E0.nSize = 0;
    ShrinkEmpty(&pDataTables->tRecords_18E0);
}
