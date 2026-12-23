// iblis: std:c++17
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

struct String_14005CCC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned
    char aBuffer[16];                       // 0x18

    ~String_14005CCC0()
    {
        if (nCapacity >= 0)
            Release(pData);
    }
};
struct String_140088C40;
void sub_0000000140088C40(String_140088C40* self, String_140088C40* other);   // 0x0000000140088C40
void sub_000000014005CFA0(String_14005CCC0* pFirst, String_14005CCC0* pLast, String_14005CCC0* pDest);   // 0x000000014005CFA0

template <typename T>
inline void Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}
inline void Swap(String_14005CCC0& tLeft, String_14005CCC0& tRight)
{
    sub_0000000140088C40((String_140088C40*)&tLeft, (String_140088C40*)&tRight);
}

__forceinline void CopyRange(String_14005CCC0* pBegin, String_14005CCC0* pEnd, String_14005CCC0* pDest)
{
    sub_000000014005CFA0(pBegin, pEnd, pDest);
}
__forceinline void DestroyRange(String_14005CCC0* p, String_14005CCC0* pEnd)
{
    for (; p != pEnd; ++p)
        p->~String_14005CCC0();
}

struct Array_141331B80
{
    String_14005CCC0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    String_14005CCC0* begin() { return pData; }
    String_14005CCC0* end() { return pData + nSize; }

    __forceinline String_14005CCC0* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        String_14005CCC0* pNew = static_cast<String_14005CCC0*>(pAllocator->pVtbl->Alloc(pAllocator, nCount * sizeof(String_14005CCC0), 16));
        CopyRange(begin(), end(), pNew);
        return pNew;
    }
};

// Swaps two arrays that may hold their elements in place: pointers when both own their storage, else the elements.
// 0x0000000141331B80
void sub_0000000141331B80(Array_141331B80* pThis, Array_141331B80* pOther)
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
    Array_141331B80* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_141331B80* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        String_14005CCC0* pTo = pLarge->begin();
        for (String_14005CCC0 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        DestroyRange(pTo, pLarge->end());
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        String_14005CCC0* pNew = pLarge->CopyElements(pLarge->nSize);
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
        String_14005CCC0* pNew = pSmall->CopyElements(pSmall->nSize);
        String_14005CCC0* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
