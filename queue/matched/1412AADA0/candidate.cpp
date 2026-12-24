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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct String_14005CCD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned
    char aBuffer[16];                       // 0x18

    ~String_14005CCD0()
    {
        if (nCapacity >= 0)
            Release(pData);
    }
};
struct String_140079DF0;
void sub_0000000140079DF0(String_140079DF0* self, String_140079DF0* other);   // 0x0000000140079DF0
void sub_000000014005CF80(String_14005CCD0* pFirst, String_14005CCD0* pLast, String_14005CCD0* pDest);   // 0x000000014005CF80

template <typename T>
inline void Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}
inline void Swap(String_14005CCD0& tLeft, String_14005CCD0& tRight)
{
    sub_0000000140079DF0((String_140079DF0*)&tLeft, (String_140079DF0*)&tRight);
}

__forceinline void CopyRange(String_14005CCD0* pBegin, String_14005CCD0* pEnd, String_14005CCD0* pDest)
{
    sub_000000014005CF80(pBegin, pEnd, pDest);
}
__forceinline void DestroyRange(String_14005CCD0* p, String_14005CCD0* pEnd)
{
    for (; p != pEnd; ++p)
        p->~String_14005CCD0();
}

struct Array_1412AADA0
{
    String_14005CCD0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    String_14005CCD0* begin() { return pData; }
    String_14005CCD0* end() { return pData + nSize; }

    __forceinline String_14005CCD0* CopyElements(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        String_14005CCD0* pNew = static_cast<String_14005CCD0*>(pAllocator->pVtbl->Alloc(pAllocator, nCount * sizeof(String_14005CCD0), 16));
        CopyRange(begin(), end(), pNew);
        return pNew;
    }
};

// Swaps two arrays that may hold their elements in place: pointers when both own their storage, else the elements.
// 0x00000001412AADA0
void sub_00000001412AADA0(Array_1412AADA0* pThis, Array_1412AADA0* pOther)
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
    Array_1412AADA0* pLarge = pOther->nSize > pThis->nSize ? pOther : pThis;
    Array_1412AADA0* pSmall = pOther->nSize > pThis->nSize ? pThis : pOther;
    if (pThis->nSize <= pOther->nCapacity && pOther->nSize <= pThis->nCapacity)
    {
        String_14005CCD0* pTo = pLarge->begin();
        for (String_14005CCD0 *p = pSmall->begin(), *pEnd = pSmall->end(); p != pEnd; ++p, ++pTo)
            Swap(*p, *pTo);
        CopyRange(pTo, pLarge->end(), pSmall->end());
        DestroyRange(pTo, pLarge->end());
        Swap(pThis->nSize, pOther->nSize);
    }
    else if (pLarge->bNotOwned)
    {
        String_14005CCD0* pNew = pLarge->CopyElements(pLarge->nSize);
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
        String_14005CCD0* pNew = pSmall->CopyElements(pSmall->nSize);
        String_14005CCD0* pLargeData = pLarge->pData;
        pSmall->bNotOwned = 0;
        pSmall->pData = pLargeData;
        pSmall->nCapacity = pLarge->nCapacity;
        pLarge->bNotOwned = 0;
        pLarge->pData = pNew;
        pLarge->nCapacity = pSmall->nSize;
        Swap(pThis->nSize, pOther->nSize);
    }
}
