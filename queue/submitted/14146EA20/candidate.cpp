struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

typedef unsigned long long size_t;
__forceinline const size_t& Min(const size_t& a, const size_t& b) { return b < a ? b : a; }
__forceinline const size_t& Min2(const size_t& a, const size_t& b) { return a < b ? a : b; }
__forceinline size_t Min3(size_t a, size_t b) { return a <= b ? a : b; }
struct String_1400357E0
{
    static const size_t npos = ~0ull;

    char* pData;                                // 0x00
    size_t nSize;                               // 0x08
    size_t nCapacity : 63;                      // 0x10
    size_t bNotOwned : 1;                       // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, size_t nLength);   // 0x000000014005CDB0
    String_1400357E0& append(const char* pText, size_t nLength);   // 0x000000014005EEE0
    __forceinline String_1400357E0& append(const String_1400357E0& t) { return append(t.pData, t.nSize); }
    __forceinline String_1400357E0 substr(size_t nFrom, size_t nCount = npos) const
    {
        const size_t nLeft = nSize - nFrom;
        return String_1400357E0(pData + nFrom, nCount >= nLeft ? nLeft : nCount);
    }
    __forceinline size_t find_first_of(const String_1400357E0& tAny, size_t nFrom = 0) const
    {
        if (nFrom > nSize)
            return npos;
        if (tAny.nSize == 0)
            return nFrom;
        for (size_t i = nFrom; i < nSize; ++i)
        {
            for (size_t j = 0; j < tAny.nSize; ++j)
            {
                if (pData[i] == tAny.pData[j])
                    return i;
            }
        }
        return npos;
    }
};

// A copy of the text without any of the characters.
// 0x000000014146EA20
String_1400357E0 sub_000000014146EA20(const String_1400357E0& tText, const String_1400357E0& tAny)
{
    String_1400357E0 tResult;
    size_t nFrom = 0;
    for (size_t nAt = tText.find_first_of(tAny); nAt != String_1400357E0::npos; nAt = tText.find_first_of(tAny, nFrom))
    {
        tResult.append(tText.substr(nFrom, nAt - nFrom));
        nFrom = nAt + 1;
    }
    tResult.append(tText.substr(nFrom));
    return tResult;
}
