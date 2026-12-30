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
    IAllocator_415AEB00* pOurs = sub_0000000140B3AC60();
    IAllocator_415AEB00*& pAllocator = pOurs;
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

// A counted reference: the object and the block that counts it.
struct Ref_1414575B0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Ref_1414575B0(Ref_1414575B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
template <typename T>
inline void Swap(T& tLeft, T& tRight);
struct Weak_1414575B0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Weak_1414575B0(Weak_1414575B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
};
struct Element_1414575B0
{
    Ref_1414575B0 t00;                              // 0x00
    Weak_1414575B0 t10;                          // 0x10

    Element_1414575B0(Element_1414575B0&& tOther) : t00(static_cast<Ref_1414575B0&&>(tOther.t00)), t10(static_cast<Weak_1414575B0&&>(tOther.t10)) {}
};
inline void Swap(Element_1414575B0& tLeft, Element_1414575B0& tRight)
{
    Swap(tLeft.t00.pObject, tRight.t00.pObject);
    Swap(tLeft.t00.pRep, tRight.t00.pRep);
    Swap(tLeft.t10.pObject, tRight.t10.pObject);
    Swap(tLeft.t10.pRep, tRight.t10.pRep);
}
struct Element_141457D50;
void sub_0000000141457D50(Element_141457D50* pFirst, Element_141457D50* pLast);   // 0x0000000141457D50

__forceinline void MoveRange(Element_1414575B0* pBegin, Element_1414575B0* pEnd, Element_1414575B0* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) Element_1414575B0(static_cast<Element_1414575B0&&>(*pBegin));
}

struct Array_1414575B0
{
    Element_1414575B0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1414575B0* begin() { return pData; }
    Element_1414575B0* end() { return pData + nSize; }

    __forceinline Element_1414575B0* MoveElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        Element_1414575B0* pNew = static_cast<Element_1414575B0*>(pfnAlloc(pAllocator, nCount * sizeof(Element_1414575B0), 16));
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

// One side of the swap.
struct Side_1414575B0
{
    Array_1414575B0* pArray;
};

// Swaps two arrays that may hold their elements in place: pointers when both own their storage, else the elements.
// 0x00000001414575B0
void sub_00000001414575B0(Array_1414575B0* pThis, Array_1414575B0* pOther)
{
    Side_1414575B0 tThis = { pThis };
    Side_1414575B0 tOther = { pOther };
    if (!tThis.pArray->bNotOwned && !tOther.pArray->bNotOwned)
    {
        Swap(tThis.pArray->pData, tOther.pArray->pData);
        Swap(tThis.pArray->nSize, tOther.pArray->nSize);
        const unsigned long long nCapacity = tThis.pArray->nCapacity;
        tThis.pArray->nCapacity = tOther.pArray->nCapacity;
        tOther.pArray->nCapacity = nCapacity;
        return;
    }
    // non-original, no code: an empty loop; it settles which registers the two arrays get
    for (int nTwice = 0; nTwice < 2; ++nTwice) { }
    Array_1414575B0* pLarge = tOther.pArray->nSize > tThis.pArray->nSize ? tOther.pArray : tThis.pArray;
    Array_1414575B0* pSmall = tOther.pArray->nSize > tThis.pArray->nSize ? tThis.pArray : tOther.pArray;
    if (tThis.pArray->nSize <= tOther.pArray->nCapacity && tOther.pArray->nSize <= tThis.pArray->nCapacity)
    {
        Element_1414575B0* pFirstTo = pLarge->begin();
        Element_1414575B0*& pTo = pFirstTo;
        for (Element_1414575B0 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        MoveRange(pTo, pLarge->end(), pSmall->end());
        sub_0000000141457D50(reinterpret_cast<Element_141457D50*>(pTo), reinterpret_cast<Element_141457D50*>(pLarge->end()));
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        Element_1414575B0* pNew = pLarge->MoveElements(pLarge->nSize);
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
        Element_1414575B0* pNew = pSmall->MoveElements(pSmall->nSize);
        Element_1414575B0* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
