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

struct Element_1403A9040
{
    unsigned int nKey;                      // 0x00
    unsigned char nType;                    // 0x04
    unsigned short nLayer;                  // 0x06
    int nValue;                             // 0x08

    Element_1403A9040(const Element_1403A9040& tOther)
        : nKey(tOther.nKey), nType(tOther.nType), nLayer(tOther.nLayer), nValue(tOther.nValue)
    {
    }
};

inline void CopyRange(const Element_1403A9040* pBegin, const Element_1403A9040* pEnd, Element_1403A9040* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_1403A9040(*pBegin);
}

struct Array_1403A9040
{
    Element_1403A9040* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1403A9040* begin() { return pData; }
    Element_1403A9040* end() { return pData + nSize; }

    __forceinline Element_1403A9040* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1403A9040* pNew = static_cast<Element_1403A9040*>(pfnAlloc(pAllocator, nCount * sizeof(Element_1403A9040), 16));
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
// 0x00000001403A9040
void sub_00000001403A9040(Array_1403A9040* pThis, Array_1403A9040* pOther)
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
    Array_1403A9040* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1403A9040* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        Element_1403A9040* pTo = pLarge->begin();
        for (Element_1403A9040 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_1403A9040* pNew = pLarge->CopyElements(pLarge->nSize);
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
        Element_1403A9040* pNew = pSmall->CopyElements(pSmall->nSize);
        Element_1403A9040* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
