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

// A counted reference: the object and the block that counts it.
struct Ref_1404C5990
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Ref_1404C5990(Ref_1404C5990&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
template <typename T>
inline void Swap(T& tLeft, T& tRight);
struct Element_1404C5990
{
    void* p00;                              // 0x00
    Ref_1404C5990 t08;                              // 0x08

    Element_1404C5990(Element_1404C5990&& tOther) : p00(tOther.p00), t08(static_cast<Ref_1404C5990&&>(tOther.t08)) {}
};
inline void Swap(Element_1404C5990& tLeft, Element_1404C5990& tRight)
{
    Swap(tLeft.p00, tRight.p00);
    Swap(tLeft.t08.pObject, tRight.t08.pObject);
    Swap(tLeft.t08.pRep, tRight.t08.pRep);
}
struct Element_1404C9920;
void sub_00000001404C9920(Element_1404C9920* pFirst, Element_1404C9920* pLast);   // 0x00000001404C9920

inline void MoveRange(Element_1404C5990* pBegin, Element_1404C5990* pEnd, Element_1404C5990* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_1404C5990(static_cast<Element_1404C5990&&>(*pBegin));
}

struct Array_1404C5990
{
    Element_1404C5990* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1404C5990* begin() { return pData; }
    Element_1404C5990* end() { return pData + nSize; }

    __forceinline Element_1404C5990* MoveElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1404C5990* pNew = static_cast<Element_1404C5990*>(pfnAlloc(pAllocator, nCount * sizeof(Element_1404C5990), 16));
        MoveRange(begin(), end(), pNew);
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
// 0x00000001404C5990
void sub_00000001404C5990(Array_1404C5990* pThis, Array_1404C5990* pOther)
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
    Array_1404C5990* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1404C5990* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        Element_1404C5990* pTo = pLarge->begin();
        for (Element_1404C5990 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        MoveRange(pTo, pLarge->end(), pSmall->end());
        sub_00000001404C9920(reinterpret_cast<Element_1404C9920*>(pTo), reinterpret_cast<Element_1404C9920*>(pLarge->end()));
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_1404C5990* pNew = pLarge->MoveElements(pLarge->nSize);
        MoveRange(pSmall->begin(), pSmall->end(), pLarge->begin());
        if (!pSmall->bNotOwned)
            Release(pSmall->pData);
        pSmall->bNotOwned = 0;
        pSmall->pData = pNew;
        pSmall->nCapacity = pLarge->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
    else
    {
        Element_1404C5990* pNew = pSmall->MoveElements(pSmall->nSize);
        Element_1404C5990* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
