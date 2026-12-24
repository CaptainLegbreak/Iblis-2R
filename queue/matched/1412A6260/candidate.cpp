// iblis: std:c++17
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct WideString_1409BA2E0;
struct WideText_141469C80;
struct String_0000000140B472D0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    wchar_t aBuffer[0x10];                  // 0x18

    String_0000000140B472D0(String_0000000140B472D0&& other);   // 0x0000000140B472D0
};
inline const unsigned long long& Min(const unsigned long long& a, const unsigned long long& b) { if (a < b) return a; return b; }
// A text of wide characters.
struct Array_A2CEF0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[0x10];                  // 0x18

    static const unsigned long long npos = ~0ull;
    Array_A2CEF0(const Array_A2CEF0& other);
    __forceinline Array_A2CEF0(const wchar_t* pText, unsigned long long nLength) { sub_00000001409B9FE0((Array_A2CEF0*)this, pText, nLength); }
    __forceinline ~Array_A2CEF0()
    {
        if (!bNotOwned)
        {
            wchar_t* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Array_A2CEF0& operator=(Array_A2CEF0&& other) { sub_00000001412A8360((WideString_1409BA2E0*)this, (const WideText_141469C80*)&other); return *this; }
    __forceinline unsigned long long FindLastOf(const wchar_t* pSet, unsigned long long nPos, unsigned long long nCount) const
    {
        const unsigned long long nEnd = nSize;
        if (nEnd < nPos)
            nPos = nEnd;
        if (nEnd == 0)
            return npos;
        unsigned long long nLast = nEnd - 1;
        nPos = nPos >= nLast ? nLast : nPos;
        for (;; --nPos)
        {
            for (unsigned long long i = 0; i < nCount; ++i)
            {
                if (pData[nPos] == pSet[i])
                    return nPos;
            }
            if (nPos == 0)
                return npos;
        }
    }
    __forceinline unsigned long long RFind(wchar_t c, unsigned long long nPos = npos) const { return FindLastOf(&c, nPos, 1); }
    __forceinline Array_A2CEF0 From(unsigned long long nFirst) const { return Array_A2CEF0(pData + nFirst, nSize - nFirst); }
    __forceinline Array_A2CEF0 Left(unsigned long long nCount) const
    {
        return Array_A2CEF0(pData, Min(nCount, nSize));
    }
    static void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0
    static void sub_00000001412A8360(WideString_1409BA2E0* pString, const WideText_141469C80* pMore);   // 0x00000001412A8360
};


// The name of a program's file without its folder and ending.
// 0x00000001412A6260
String_0000000140B472D0 sub_00000001412A6260(Array_A2CEF0 tPath)
{
    const unsigned long long nSlash = tPath.RFind(L'\\');
    if (nSlash != Array_A2CEF0::npos)
        tPath = tPath.From(nSlash + 1);
    const unsigned long long nDot = tPath.RFind(L'.');
    if (nDot != Array_A2CEF0::npos)
        tPath = tPath.Left(nDot);
    return (String_0000000140B472D0&&)tPath;
}
