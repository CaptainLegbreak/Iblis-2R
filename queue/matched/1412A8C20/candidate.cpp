#include <string>
void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
[[noreturn]] void sub_0000000140751550();   // 0x0000000140751550

// The standard library's wide string layout: eight characters in place, or a pointer once the capacity reaches 8.
struct WString_1412A8C20
{
    union
    {
        wchar_t aBuffer[8];
        wchar_t* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    WString_1412A8C20(const WString_1412A8C20& o);

    const wchar_t* Data() const
    {
        const wchar_t* pData = aBuffer;
        if (nCapacity >= 8)
            pData = pPtr;
        return pData;
    }
};

// The engine allocator's allocate for wide characters: fails on a count whose byte size would overflow.
inline wchar_t* AllocateWide(unsigned long long nCount)
{
    if (nCount > 0x7FFFFFFFFFFFFFFF)
        sub_0000000140751550();
    return (wchar_t*)sub_0000000140752F30(nCount * sizeof(wchar_t));
}

// Copy-constructs the wide string from another (the library's copy constructor: size and capacity start at zero, then
// the construct-from-lvalue step): short strings copy the in-place buffer, longer ones get storage rounded up to a
// multiple of 8 characters minus one.
// 0x00000001412A8C20
WString_1412A8C20::WString_1412A8C20(const WString_1412A8C20& o) : nSize(0), nCapacity(0)
{
    unsigned long long nSourceSize = o.nSize;
    const wchar_t* pSource = o.Data();
    if (nSourceSize < 8)
    {
        std::char_traits<wchar_t>::copy(aBuffer, pSource, 8);
        nSize = nSourceSize;
        nCapacity = 7;
        return;
    }
    unsigned long long nNewCapacity = nSourceSize | 7;
    nNewCapacity = nNewCapacity > 0x7FFFFFFFFFFFFFFE ? 0x7FFFFFFFFFFFFFFE : nNewCapacity;
    wchar_t* pData = AllocateWide(nNewCapacity + 1);
    pPtr = pData;
    std::char_traits<wchar_t>::copy(pData, pSource, nSourceSize + 1);
    nSize = nSourceSize;
    nCapacity = nNewCapacity;
}
