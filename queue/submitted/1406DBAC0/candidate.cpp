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


inline void CopyRange(const unsigned int* pBegin, const unsigned int* pEnd, unsigned int* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) unsigned int(*pBegin);
}

struct Array_1406DBAC0
{
    unsigned int* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    unsigned int* begin() { return pData; }
    unsigned int* end() { return pData + nSize; }

    __forceinline unsigned int* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        unsigned int* pNew = static_cast<unsigned int*>(pfnAlloc(pAllocator, nCount * sizeof(unsigned int), 16));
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
// 0x00000001406DBAC0
void sub_00000001406DBAC0(Array_1406DBAC0* pThis, Array_1406DBAC0* pOther)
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
    Array_1406DBAC0* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1406DBAC0* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize > pOther->nCapacity || pOther->nSize > pThis->nCapacity)
    {
        if (pLarge->bNotOwned)
        {
            unsigned int* pNew = pLarge->CopyElements(pLarge->nSize);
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
            unsigned int* pNew = pSmall->CopyElements(pSmall->nSize);
            unsigned int* pLargeData = pLarge->pData;
            pSmall->bNotOwned = 0;
            pSmall->pData = pLargeData;
            pSmall->nCapacity = pLarge->nCapacity;
            pLarge->bNotOwned = 0;
            pLarge->pData = pNew;
            pLarge->nCapacity = pSmall->nSize;
            Swap(pThis->nSize, pOther->nSize);
        }
    }
    else
    {
        unsigned int* pTo = pLarge->begin();
        for (unsigned int *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        Swap(pThis->nSize, pOther->nSize);
    }
}
