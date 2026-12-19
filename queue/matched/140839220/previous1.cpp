// Copy-constructs a range of small arrays (three inline 8-byte slots each) into uninitialized storage and returns
// the end of the copies.
struct SmallArray_140839220
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void* aInline[3];                       // 0x18

    SmallArray_140839220()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 3;
        bNotOwned = 1;
    }
};

void sub_000000014057EA60(SmallArray_140839220* pThis, const SmallArray_140839220* pOther);   // 0x000000014057EA60

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// 0x0000000140839220
SmallArray_140839220* sub_0000000140839220(void* pAllocator, const SmallArray_140839220* pFirst, const SmallArray_140839220* pLast, SmallArray_140839220* pDest)
{
    (void)pAllocator;
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<char*>(pDest);
        do
        {
            new (pDest) SmallArray_140839220();
            sub_000000014057EA60(pDest, reinterpret_cast<const SmallArray_140839220*>(reinterpret_cast<char*>(pDest) + nDelta));
            ++pDest;
        } while (reinterpret_cast<const SmallArray_140839220*>(reinterpret_cast<char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}
