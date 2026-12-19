#include <string>
void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00
[[noreturn]] void sub_00000001407C2090();   // 0x00000001407C2090

// The standard library's wide string layout: eight characters in place, or a pointer once the capacity reaches 8.
struct WString_14132F290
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
        sub_00000001407C2090();
    return (wchar_t*)sub_00000001407C3B00(nCount * sizeof(wchar_t));
}

// Copy-constructs the wide string from another (the library's construct-from-lvalue step): short strings copy the
// in-place buffer, longer ones get storage rounded up to a multiple of 8 characters minus one.
// 0x000000014132F290
void sub_000000014132F290(WString_14132F290* pThis, const WString_14132F290* pOther)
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
