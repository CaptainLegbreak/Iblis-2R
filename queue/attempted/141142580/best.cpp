struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_141142580
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Entry_141142580
{
    unsigned long long nValue;      // 0x00
    String_140035890 tText;         // 0x08
};

struct Array_141142580
{
    Entry_141142580* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is not owned
};

static inline Allocator_141142580* GetAllocator_141142580()
{
    return reinterpret_cast<Allocator_141142580*>(sub_0000000140BB4BD0());
}

static inline void Deallocate_141142580(void* pMemory)
{
    GetAllocator_141142580()->Free(pMemory);
}

static inline void CopyEntry_141142580(Entry_141142580* pDest, const Entry_141142580* pSrc)
{
    pDest->nValue = pSrc->nValue;
    sub_000000014005CDA0(&pDest->tText, pSrc->tText.pData, pSrc->tText.nSize);
}

// Appends a copy of pEntry, growing the storage by half when full; pEntry may point into the array itself.
// 0x0000000141142580
void sub_0000000141142580(Array_141142580* pArray, const Entry_141142580* pEntry)
{
    Entry_141142580* pData = pArray->pData;
    long long nIndex = pEntry - pData;
    unsigned long long nFlags = pArray->nCapacity;
    unsigned long long nCapacity = nFlags & 0x7FFFFFFFFFFFFFFF;
    if (pArray->nSize == nCapacity && nCapacity + 1 > nCapacity)
    {
        unsigned long long nGrow = (nFlags >> 1) & 0x3FFFFFFFFFFFFFFF;
        unsigned long long nNew = nCapacity + (nCapacity + nGrow >= nCapacity + 1 ? nGrow : 1);
        pArray->nCapacity = (nFlags & 0x8000000000000000) | (nNew & 0x7FFFFFFFFFFFFFFF);
        pData = static_cast<Entry_141142580*>(GetAllocator_141142580()->Allocate(nNew * sizeof(Entry_141142580), 16));
        Entry_141142580* pDest = pData;
        for (Entry_141142580 *pIt = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pIt != pEnd; ++pIt, ++pDest)
            CopyEntry_141142580(pDest, pIt);
        for (Entry_141142580 *pEnd = pArray->pData + pArray->nSize, *pIt = pArray->pData; pIt != pEnd; ++pIt)
        {
            if (static_cast<long long>(pIt->tText.nCapacity) >= 0)
                Deallocate_141142580(pIt->tText.pData);
        }
        Entry_141142580* pOld = pArray->pData;
        if (static_cast<long long>(pArray->nCapacity) >= 0)
            Deallocate_141142580(pOld);
        pArray->nCapacity &= 0x7FFFFFFFFFFFFFFF;
        pArray->pData = pData;
    }
    if (static_cast<unsigned long long>(nIndex) < pArray->nSize)
        CopyEntry_141142580(&pData[pArray->nSize], &pData[nIndex]);
    else
        CopyEntry_141142580(&pData[pArray->nSize], pEntry);
    ++pArray->nSize;
}
