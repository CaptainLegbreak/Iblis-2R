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


inline void CopyRange(const char* pBegin, const char* pEnd, char* pDest)
{
    for (; pBegin != pEnd; ++pDest, ++pBegin)
        new (pDest) char(*pBegin);
}

struct Array_1405183D0
{
    char* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    char* begin() { return pData; }
    char* end() { return pData + nSize; }

    __forceinline char* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAlloc = pAllocator->pVtbl->Alloc;
        char* pNew = static_cast<char*>(pfnAlloc(pAllocator, nCount * sizeof(char), 16));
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
// 0x00000001405183D0
void sub_00000001405183D0(Array_1405183D0* pThis, Array_1405183D0* pOther)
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
    Array_1405183D0* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1405183D0* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize > pOther->nCapacity || pOther->nSize > pThis->nCapacity)
    {
        if (pLarge->bNotOwned)
        {
            char* pNew = pLarge->CopyElements(pLarge->nSize);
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
            char* pNew = pSmall->CopyElements(pSmall->nSize);
            char* pLargeData = pLarge->pData;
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
        char* pTo = pLarge->begin();
        for (char *pEnd = pSmall->end(), *p = pSmall->begin(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        Swap(pThis->nSize, pOther->nSize);
    }
}
