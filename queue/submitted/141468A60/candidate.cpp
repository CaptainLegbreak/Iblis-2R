// iblis: std:c++17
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

struct Array_A2CEF0;
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0
struct WideString
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                        // 0x18

    __forceinline WideString() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline WideString(const wchar_t* pText, unsigned long long nLength) { sub_00000001409B9FE0(reinterpret_cast<Array_A2CEF0*>(this), pText, nLength); }
    __forceinline ~WideString()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

__forceinline int CompareChars(const wchar_t* a, const wchar_t* b, unsigned long long n)
{
    for (; 0 < n; --n, ++a, ++b)
    {
        if (*a != *b)
            return *a < *b ? -1 : +1;
    }
    return 0;
}
// The text library's comparison of two pieces.
__forceinline int CompareN(const wchar_t* a, const wchar_t* b, unsigned long long n) { return n ? CompareChars(a, b, n) : 0; }
__forceinline int Compare(const wchar_t* a, unsigned long long nA, const wchar_t* b, unsigned long long nB)
{
    const unsigned long long n = nB < nA ? nB : nA;
    const int r = CompareN(a, b, n);
    if (r != 0)
        return r;
    return (int)nA - (int)nB;
}
// The text library's search for one piece in another.
__forceinline unsigned long long Find(const wchar_t* p, unsigned long long nSize, const wchar_t* pFind, unsigned long long nFrom, unsigned long long nFind)
{
    for (unsigned long long n = nFrom; n + nFind <= nSize; ++n)
    {
        for (unsigned long long i = 0; ; ++i)
        {
            if (i >= nFind)
                return n;
            if (p[n + i] != pFind[i])
                break;
        }
    }
    return ~0ull;
}
__forceinline WideString Substr(const WideString& t, unsigned long long nPos, unsigned long long nCount = ~0ull)
{
    unsigned long long nLeft = t.nSize - nPos;
    if (nCount < nLeft)
        nLeft = nCount;
    return WideString(t.pData + nPos, nLeft);
}
__forceinline int CompareText(const WideString& a, const WideString& b) { return Compare(a.pData, a.nSize, b.pData, b.nSize); }
// The number at the end of a device's path, such as the 0 of \Device\Harddisk0\Partition1, or an empty text.
// 0x0000000141468A60
WideString sub_0000000141468A60(const WideString& tPath)
{
    const WideString tPrefix(L"\\Device\\Harddisk", 16);
    if (CompareText(Substr(tPath, 0, tPrefix.nSize), tPrefix) != 0)
        return WideString();
    const WideString tRest(Substr(tPath, tPrefix.nSize));
    const wchar_t c = L'\\';
    return Substr(tRest, 0, Find(tRest.pData, tRest.nSize, &c, 0, 1));
}
