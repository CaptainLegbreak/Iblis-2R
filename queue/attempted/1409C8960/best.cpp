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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct Element_1409C8960
{
    int nValue;                             // 0x00
};

inline void CopyRange(const Element_1409C8960* pBegin, const Element_1409C8960* pEnd, Element_1409C8960* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        *pDest = *pBegin;
}

struct Array_1409C8960
{
    Element_1409C8960* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1409C8960* begin() { return pData; }
    Element_1409C8960* end() { return pData + nSize; }

    __forceinline Element_1409C8960* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1409C8960* pNew = static_cast<Element_1409C8960*>(pfnAlloc(pAllocator, nCount * sizeof(Element_1409C8960), 16));
        CopyRange(begin(), end(), pNew);
        return pNew;
    }
};
extern Array_1409C8960 g_0000000141E532E8;   // 0x0000000141E532E8

template <typename T>
inline void Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

// Swaps two arrays that may hold their elements in place: pointers when both own their storage, else the elements.
// 0x00000001409C8960
void sub_00000001409C8960(void* unused, Array_1409C8960* pOther)
{
    Array_1409C8960* pGlobal = &g_0000000141E532E8;

    if (!pGlobal->bNotOwned && !pOther->bNotOwned)
    {
        Swap(pGlobal->pData, pOther->pData);
        Swap(pGlobal->nSize, pOther->nSize);
        const unsigned long long nCapacity = pGlobal->nCapacity;
        pGlobal->nCapacity = pOther->nCapacity;
        pOther->nCapacity = nCapacity;
        return;
    }
    Array_1409C8960* pLarge = pOther->nSize > pGlobal->nSize ? pOther : pGlobal;
    Array_1409C8960* pSmall = pOther->nSize > pGlobal->nSize ? pGlobal : pOther;
    if (pGlobal->nSize <= pOther->nCapacity && pOther->nSize <= pGlobal->nCapacity)
    {
        Element_1409C8960* pTo = pLarge->begin();
        for (Element_1409C8960 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        Swap(pGlobal->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_1409C8960* pNew = pLarge->CopyElements(pLarge->nSize);
        CopyRange(pSmall->begin(), pSmall->end(), pLarge->begin());
        if (!pSmall->bNotOwned)
            Release(pSmall->pData);
        pSmall->bNotOwned = 0;
        pSmall->pData = pNew;
        pSmall->nCapacity = pLarge->nSize;
        Swap(pGlobal->nSize, pOther->nSize);
    }
    else
    {
        Element_1409C8960* pNew = pSmall->CopyElements(pSmall->nSize);
        Element_1409C8960* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pGlobal->nSize, pOther->nSize);
    }
}
