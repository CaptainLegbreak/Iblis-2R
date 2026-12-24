#include <string>
void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
[[noreturn]] void sub_0000000140751550();   // 0x0000000140751550

// The standard library's wide string layout: eight characters in place, or a pointer once the capacity reaches 8.
struct WString_1412A8CE0
{
    union
    {
        wchar_t aBuffer[8];
        wchar_t* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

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

// Copy-constructs the wide string from another (the library's construct-from-lvalue step): short strings copy the
// in-place buffer, longer ones get storage rounded up to a multiple of 8 characters minus one.
// 0x00000001412A8CE0
void sub_00000001412A8CE0(WString_1412A8CE0* pThis, const WString_1412A8CE0* pOther)
{
    unsigned long long nSize = pOther->nSize;
    const wchar_t* pSource = pOther->Data();
    if (nSize < 8)
    {
        std::char_traits<wchar_t>::copy(pThis->aBuffer, pSource, 8);
        pThis->nSize = nSize;
        pThis->nCapacity = 7;
        return;
    }
    unsigned long long nCapacity = nSize | 7;
    nCapacity = nCapacity > 0x7FFFFFFFFFFFFFFE ? 0x7FFFFFFFFFFFFFFE : nCapacity;
    wchar_t* pData = AllocateWide(nCapacity + 1);
    pThis->pPtr = pData;
    std::char_traits<wchar_t>::copy(pData, pSource, nSize + 1);
    pThis->nSize = nSize;
    pThis->nCapacity = nCapacity;
}
