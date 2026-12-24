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

struct Block_14050CF60
{
    float a[4];
};
struct Element_14050CF60
{
    Block_14050CF60 a[8];
};

__forceinline void CopyRange(const Element_14050CF60* pBegin, const Element_14050CF60* pEnd, Element_14050CF60* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_14050CF60(*pBegin);
}

struct Array_14050CF60
{
    Element_14050CF60* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_14050CF60* begin() { return pData; }
    Element_14050CF60* end() { return pData + nSize; }

    __forceinline Element_14050CF60* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_14050CF60* pNew = static_cast<Element_14050CF60*>(pfnAlloc(pAllocator, nCount * sizeof(Element_14050CF60), 16));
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
// 0x000000014050CF60
void sub_000000014050CF60(Array_14050CF60* pThis, Array_14050CF60* pOther)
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
    Array_14050CF60* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_14050CF60* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        Element_14050CF60* pTo = pLarge->begin();
        for (Element_14050CF60 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_14050CF60* pNew = pLarge->CopyElements(pLarge->nSize);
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
        Element_14050CF60* pNew = pSmall->CopyElements(pSmall->nSize);
        Element_14050CF60* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
