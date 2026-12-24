#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pSlot2;
    void* pSlot3;
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct Block_1405ABDC0
{
    alignas(16) float a[4];
};
struct Element_1405ABDC0
{
    Block_1405ABDC0 a[5];
};

inline void CopyRange(const Element_1405ABDC0* pBegin, const Element_1405ABDC0* pEnd, Element_1405ABDC0* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_1405ABDC0(*pBegin);
}

struct Array_1405ABDC0
{
    Element_1405ABDC0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1405ABDC0* begin() { return pData; }
    Element_1405ABDC0* end() { return pData + nSize; }

    __forceinline Element_1405ABDC0* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1405ABDC0* pNew = static_cast<Element_1405ABDC0*>(pfnAlloc(pAllocator, nCount * sizeof(Element_1405ABDC0), 16));
        CopyRange(begin(), end(), pNew);
        return pNew;
    }
};

template <typename T>
inline void Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

// Swaps two arrays that may hold their elements in place: pointers when both own their storage, else the elements.
// 0x00000001405ABDC0
void sub_00000001405ABDC0(Array_1405ABDC0* pThis, Array_1405ABDC0* pOther)
{
    if (!pThis->bNotOwned && !pOther->bNotOwned)
    {
        Swap(pThis->pData, pOther->pData);
        Swap(pThis->nSize, pOther->nSize);
        const unsigned long long nCapacity = pThis->nCapacity;
        pThis->nCapacity = pOther->nCapacity;
        pOther->nCapacity = nCapacity;
        return;
    }
    Array_1405ABDC0* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1405ABDC0* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        Element_1405ABDC0* pTo = pLarge->begin();
        for (Element_1405ABDC0 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_1405ABDC0* pNew = pLarge->CopyElements(pLarge->nSize);
        CopyRange(pSmall->begin(), pSmall->end(), pLarge->begin());
        if (!pSmall->bNotOwned)
            Release(pSmall->pData);
        pSmall->bNotOwned = 0;
        pSmall->pData = pNew;
        pSmall->nCapacity = pLarge->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
    else
    {
        Element_1405ABDC0* pNew = pSmall->CopyElements(pSmall->nSize);
        Element_1405ABDC0* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
