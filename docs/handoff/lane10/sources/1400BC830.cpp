#include <new>
struct IAllocator_1400BC830;
struct AllocatorVtbl_1400BC830
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_1400BC830* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(IAllocator_1400BC830* pThis, void* pMemory);
};
struct IAllocator_1400BC830
{
    AllocatorVtbl_1400BC830* pVtbl;
};
IAllocator_1400BC830* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in 0x00000001400A77F0

inline void FreeMemory(void* pMemory)
{
    IAllocator_1400BC830* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
}

struct String_1400BC830;
void sub_0000000140069E00(String_1400BC830* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_000000014005CDA0(String_1400BC830* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string with a 16-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_1400BC830
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400BC830(const String_1400BC830& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
    ~String_1400BC830()
    {
        if (!bNotOwned)
            FreeMemory(pData);
    }
};

// An array of strings; the capacity's top bit marks storage it does not own.
struct StringArray_1400BC830
{
    String_1400BC830* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    StringArray_1400BC830& operator=(const StringArray_1400BC830& tOther);
};


inline String_1400BC830* UninitializedCopy(const String_1400BC830* pFirst, const String_1400BC830* pLast, String_1400BC830* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) String_1400BC830(*pFirst);
    return pDest;
}
inline void UninitializedCopy2(const String_1400BC830* pFirst, const String_1400BC830* pLast, String_1400BC830* pDest)
{
    while (pFirst != pLast)
        new (pDest++) String_1400BC830(*pFirst++);
}
// 0x00000001400BC830
StringArray_1400BC830& StringArray_1400BC830::operator=(const StringArray_1400BC830& tOther)
{
    if (this == &tOther)
        return *this;
    const unsigned long long nOther = tOther.nSize;
    const unsigned long long nOwn = nSize;
    String_1400BC830* pDest = pData;
    if (nOther <= nOwn) {
        for (const String_1400BC830 *pSrc = tOther.pData, *pEnd = tOther.pData + tOther.nSize; pSrc != pEnd; ++pDest, ++pSrc)
            sub_0000000140069E00(pDest, pSrc->pData, pSrc->nSize);
        for (String_1400BC830* pEnd = pData + nSize; pDest != pEnd; ++pDest)
            pDest->~String_1400BC830();
        nSize = tOther.nSize;
    } else if (tOther.nSize <= nCapacity) {
        for (const String_1400BC830 *pSrc = tOther.pData, *pEnd = tOther.pData + nSize; pSrc != pEnd; ++pDest, ++pSrc)
            sub_0000000140069E00(pDest, pSrc->pData, pSrc->nSize);
        UninitializedCopy(tOther.pData + nSize, tOther.pData + tOther.nSize, pDest);
        nSize = tOther.nSize;
    } else {
        for (String_1400BC830* pEnd = pData + nSize; pDest != pEnd; ++pDest)
            pDest->~String_1400BC830();
        if (!bNotOwned)
            FreeMemory(pData);
        pData = nullptr;
        unsigned long long nCount = tOther.nSize;
        IAllocator_1400BC830* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        String_1400BC830* pNew = (String_1400BC830*)pfnAllocate(pAllocator, nCount * sizeof(String_1400BC830), 16);
        String_1400BC830* pOut = pNew;
        for (const String_1400BC830 *pSrc = tOther.pData, *pEnd = tOther.pData + tOther.nSize; pSrc != pEnd; ++pOut, ++pSrc)
            sub_000000014005CDA0(pOut, pSrc->pData, pSrc->nSize);
        nSize = tOther.nSize;
        nCapacity = tOther.nSize;
        pData = pNew;
        bNotOwned = 0;
    }
    return *this;
}
