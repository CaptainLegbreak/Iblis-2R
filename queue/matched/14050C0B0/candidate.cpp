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
struct Ref_14050C0B0
{
    void* pObject;                          // 0x00
    struct RefCount* pRep;                             // 0x08

    Ref_14050C0B0(Ref_14050C0B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
template <typename T>
inline void Swap(T& tLeft, T& tRight);
typedef Ref_14050C0B0 Element_14050C0B0;
inline void Swap(Ref_14050C0B0& tLeft, Ref_14050C0B0& tRight)
{
    Swap(tLeft.pObject, tRight.pObject);
    // non-original, no code: an empty loop. With it the compiler orders the operands or registers as the original.
    for (int nOnce = 1; nOnce; --nOnce) {}
    Swap(tLeft.pRep, tRight.pRep);
}
struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

__forceinline void MoveRange(Element_14050C0B0* pBegin, Element_14050C0B0* pEnd, Element_14050C0B0* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_14050C0B0(static_cast<Element_14050C0B0&&>(*pBegin));
}

struct Array_14050C0B0
{
    Element_14050C0B0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_14050C0B0* begin() { return pData; }
    Element_14050C0B0* end() { return pData + nSize; }

    __forceinline Element_14050C0B0* MoveElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_14050C0B0* pNew = static_cast<Element_14050C0B0*>(pfnAlloc(pAllocator, nCount * sizeof(Element_14050C0B0), 16));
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
// 0x000000014050C0B0
void sub_000000014050C0B0(Array_14050C0B0* pThis, Array_14050C0B0* pOther)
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
    Array_14050C0B0* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_14050C0B0* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        Element_14050C0B0* pTo = pLarge->begin();
        for (Element_14050C0B0 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        MoveRange(pTo, pLarge->end(), pSmall->end());
        sub_00000001404D9940(reinterpret_cast<SharedPtr_1404D9940*>(pTo), reinterpret_cast<SharedPtr_1404D9940*>(pLarge->end()));
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_14050C0B0* pNew = pLarge->MoveElements(pLarge->nSize);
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
        Element_14050C0B0* pNew = pSmall->MoveElements(pSmall->nSize);
        Element_14050C0B0* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
