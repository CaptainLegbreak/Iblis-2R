// iblis: std:c++17
struct AllocatorObject_1400A7600
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
AllocatorObject_1400A7600* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs declared as in the move constructor's unit, which passes the string untyped

struct Entry_1400A7600
{
    String_000000014005D060 tFirst;     // 0x00
    String_000000014005D060 tSecond;    // 0x28
    String_000000014005D060 tThird;     // 0x50
    int nValue;                         // 0x78

    Entry_1400A7600(Entry_1400A7600&& tOther)
        : tFirst(static_cast<String_000000014005D060&&>(tOther.tFirst)),
          tSecond(static_cast<String_000000014005D060&&>(tOther.tSecond)),
          tThird(static_cast<String_000000014005D060&&>(tOther.tThird)),
          nValue(tOther.nValue)
    {
    }
};

void sub_1400A7920_DestroyRange(Entry_1400A7600* pFirst, Entry_1400A7600* pLast);   // 0x00000001400A7920
// iblis: differs the range's element type is named for this unit

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct GrowArray_1400A7600
{
    Entry_1400A7600* pData;                        // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void CopyEntry_1400A7600(Entry_1400A7600* pDest, const Entry_1400A7600* pSource)
{
    sub_000000014005CDA0(&pDest->tFirst, pSource->tFirst.pData, pSource->tFirst.nSize);
    sub_000000014005CDA0(&pDest->tSecond, pSource->tSecond.pData, pSource->tSecond.nSize);
    sub_000000014005CDA0(&pDest->tThird, pSource->tThird.pData, pSource->tThird.nSize);
    pDest->nValue = pSource->nValue;
}

inline void* Allocate_1400A7600(GrowArray_1400A7600* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    return sub_0000000140BB4BD0()->Allocate(nCapacity * sizeof(Entry_1400A7600), 16);
}

inline void Reserve_1400A7600(GrowArray_1400A7600* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Entry_1400A7600* pNew = (Entry_1400A7600*)Allocate_1400A7600(pArray, nMinimum);
        Entry_1400A7600* pOut = pNew;
        Entry_1400A7600* pEnd = pArray->pData + pArray->nCount;
        for (Entry_1400A7600* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
        pOut->Entry_1400A7600::Entry_1400A7600(static_cast<Entry_1400A7600&&>(*pIn));
        sub_1400A7920_DestroyRange(pArray->pData, pArray->pData + pArray->nCount);
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1400A7600* pAllocator = sub_0000000140BB4BD0();
            pAllocator->Free(pOld);
        }
        pArray->bFlag = 0;
        pArray->pData = pNew;
    }
}

// Appends a copy of a 128-byte entry (three strings and an int), growing the storage by half when full;
// the source may live inside the array itself.
// 0x00000001400A7600
void sub_00000001400A7600(GrowArray_1400A7600* pArray, const Entry_1400A7600* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        Reserve_1400A7600(pArray, pArray->nCapacity + 1);
    Entry_1400A7600* pDest = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        CopyEntry_1400A7600(pDest, &pArray->pData[nIndex]);
    else
        CopyEntry_1400A7600(pDest, pValue);
    ++pArray->nCount;
}
