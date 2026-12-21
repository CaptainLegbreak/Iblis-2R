#include <string>
void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00
[[noreturn]] void sub_00000001407C2090();   // 0x00000001407C2090
[[noreturn]] void sub_00000001407C20B0();   // 0x00000001407C20B0
// iblis: differs declared noreturn here: it throws the string-too-long error and the caller ends its call with int3

// The standard library's wide string layout: eight characters in place, or a pointer once the capacity reaches 8.
struct WString_14136D6A0
{
    union
    {
        wchar_t aBuffer[8];
        wchar_t* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    WString_14136D6A0(const wchar_t* pSource, unsigned long long nCount);
};

// The engine allocator's allocate for wide characters: fails on a count whose byte size would overflow.
inline wchar_t* AllocateWide_14136D6A0(unsigned long long nCount)
{
    if (nCount > 0x7FFFFFFFFFFFFFFF)
        sub_00000001407C2090();
    return (wchar_t*)sub_00000001407C3B00(nCount * sizeof(wchar_t));
}

// The library's growth rule: the request, or half again the old capacity if that is more, capped at the maximum.
inline unsigned long long CalculateGrowth_14136D6A0(unsigned long long nRequested, unsigned long long nOld, unsigned long long nMax)
{
    if (nRequested > nMax)
        return nMax;
    if (nOld > nMax - nOld / 2)
        return nMax;
    const unsigned long long nGeometric = nOld + nOld / 2;
    if (nGeometric < nRequested)
        return nRequested;
    return nGeometric;
}

// Constructs the wide string from nCount characters at pSource (the library's construct-from-pointer step): short
// strings go in place, longer ones get storage rounded up to a multiple of 8 characters minus one (at least 10).
// 0x000000014136D6A0
WString_14136D6A0::WString_14136D6A0(const wchar_t* pSource, unsigned long long nCount)
{
    nCapacity = 7;
    nSize = 0;
    aBuffer[0] = 0;
    if (nCount <= 7)
    {
        nSize = nCount;
        std::char_traits<wchar_t>::copy(aBuffer, pSource, nCount);
        aBuffer[nCount] = 0;
        return;
    }
    const unsigned long long nMax = 0x7FFFFFFFFFFFFFFE;
    if (nCount <= nMax)
    {
        unsigned long long nNewCapacity = nCount | 7;
        if (nNewCapacity > nMax)
            nNewCapacity = nMax;
        else
            nNewCapacity = nNewCapacity < 10 ? 10 : nNewCapacity;
        wchar_t* pData = AllocateWide_14136D6A0(nNewCapacity + 1);
        nSize = nCount;
        nCapacity = nNewCapacity;
        std::char_traits<wchar_t>::copy(pData, pSource, nCount);
        pData[nCount] = 0;
        pPtr = pData;
        return;
    }
    sub_00000001407C20B0();
}
