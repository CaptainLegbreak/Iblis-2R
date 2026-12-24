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

// A counted reference: the object and the block that counts it.
struct Ref_1414E5BE0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Ref_1414E5BE0(Ref_1414E5BE0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
template <typename T>
inline void Swap(T& tLeft, T& tRight);
struct Weak_1414E5BE0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Weak_1414E5BE0(Weak_1414E5BE0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
};
struct Element_1414E5BE0
{
    Ref_1414E5BE0 t00;                              // 0x00
    Weak_1414E5BE0 t10;                          // 0x10

    Element_1414E5BE0(Element_1414E5BE0&& tOther) : t00(static_cast<Ref_1414E5BE0&&>(tOther.t00)), t10(static_cast<Weak_1414E5BE0&&>(tOther.t10)) {}
};
inline void Swap(Element_1414E5BE0& tLeft, Element_1414E5BE0& tRight)
{
    Swap(tLeft.t00.pObject, tRight.t00.pObject);
    Swap(tLeft.t00.pRep, tRight.t00.pRep);
    Swap(tLeft.t10.pObject, tRight.t10.pObject);
    Swap(tLeft.t10.pRep, tRight.t10.pRep);
}
struct Element_1414E6380;
void sub_00000001414E6380(Element_1414E6380* pFirst, Element_1414E6380* pLast);   // 0x00000001414E6380

__forceinline void MoveRange(Element_1414E5BE0* pBegin, Element_1414E5BE0* pEnd, Element_1414E5BE0* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_1414E5BE0(static_cast<Element_1414E5BE0&&>(*pBegin));
}

struct Array_1414E5BE0
{
    Element_1414E5BE0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1414E5BE0* begin() { return pData; }
    Element_1414E5BE0* end() { return pData + nSize; }

    __forceinline Element_1414E5BE0* MoveElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1414E5BE0* pNew = static_cast<Element_1414E5BE0*>(pfnAlloc(pAllocator, nCount * sizeof(Element_1414E5BE0), 16));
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
// 0x00000001414E5BE0
void sub_00000001414E5BE0(Array_1414E5BE0* pThis, Array_1414E5BE0* pOther)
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
    Array_1414E5BE0* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1414E5BE0* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        Element_1414E5BE0* pTo = pLarge->begin();
        for (Element_1414E5BE0 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        MoveRange(pTo, pLarge->end(), pSmall->end());
        sub_00000001414E6380(reinterpret_cast<Element_1414E6380*>(pTo), reinterpret_cast<Element_1414E6380*>(pLarge->end()));
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_1414E5BE0* pNew = pLarge->MoveElements(pLarge->nSize);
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
        Element_1414E5BE0* pNew = pSmall->MoveElements(pSmall->nSize);
        Element_1414E5BE0* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
