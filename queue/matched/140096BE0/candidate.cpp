// iblis: std:c++17
struct AllocatorObject_140096BE0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
AllocatorObject_140096BE0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs declared as in the move constructor's unit, which passes the string untyped

struct Entry_140096BE0
{
    String_000000014005D040 tFirst;     // 0x00
    String_000000014005D040 tSecond;    // 0x28
    String_000000014005D040 tThird;     // 0x50
    int nValue;                         // 0x78

    Entry_140096BE0(Entry_140096BE0&& tOther)
        : tFirst(static_cast<String_000000014005D040&&>(tOther.tFirst)),
          tSecond(static_cast<String_000000014005D040&&>(tOther.tSecond)),
          tThird(static_cast<String_000000014005D040&&>(tOther.tThird)),
          nValue(tOther.nValue)
    {
    }
};

void sub_140096F00_DestroyRange(Entry_140096BE0* pFirst, Entry_140096BE0* pLast);   // 0x0000000140096F00
// iblis: differs the range's element type is named for this unit

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct GrowArray_140096BE0
{
    Entry_140096BE0* pData;                        // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void CopyEntry_140096BE0(Entry_140096BE0* pDest, const Entry_140096BE0* pSource)
{
    sub_000000014005CDB0(&pDest->tFirst, pSource->tFirst.pData, pSource->tFirst.nSize);
    sub_000000014005CDB0(&pDest->tSecond, pSource->tSecond.pData, pSource->tSecond.nSize);
    sub_000000014005CDB0(&pDest->tThird, pSource->tThird.pData, pSource->tThird.nSize);
    pDest->nValue = pSource->nValue;
}

inline void* Allocate_140096BE0(GrowArray_140096BE0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    return sub_0000000140B3AC60()->Allocate(nCapacity * sizeof(Entry_140096BE0), 16);
}

inline void Reserve_140096BE0(GrowArray_140096BE0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Entry_140096BE0* pNew = (Entry_140096BE0*)Allocate_140096BE0(pArray, nMinimum);
        Entry_140096BE0* pOut = pNew;
        Entry_140096BE0* pEnd = pArray->pData + pArray->nCount;
        for (Entry_140096BE0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
        pOut->Entry_140096BE0::Entry_140096BE0(static_cast<Entry_140096BE0&&>(*pIn));
        sub_140096F00_DestroyRange(pArray->pData, pArray->pData + pArray->nCount);
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_140096BE0* pAllocator = sub_0000000140B3AC60();
            pAllocator->Free(pOld);
        }
        pArray->bFlag = 0;
        pArray->pData = pNew;
    }
}

// Appends a copy of a 128-byte entry (three strings and an int), growing the storage by half when full;
// the source may live inside the array itself.
// 0x0000000140096BE0
void sub_0000000140096BE0(GrowArray_140096BE0* pArray, const Entry_140096BE0* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        Reserve_140096BE0(pArray, pArray->nCapacity + 1);
    Entry_140096BE0* pDest = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        CopyEntry_140096BE0(pDest, &pArray->pData[nIndex]);
    else
        CopyEntry_140096BE0(pDest, pValue);
    ++pArray->nCount;
}
