#include <string>
void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30

// The standard library's string layout: sixteen characters in place, or a pointer once the capacity reaches 16.
struct String_140B46FA0
{
    union
    {
        char aBuffer[16];
        char* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_140B46FA0(const String_140B46FA0& o);

    const char* Data() const
    {
        const char* pData = aBuffer;
        if (nCapacity >= 16)
            pData = pPtr;
        return pData;
    }
};

// Copy-constructs the string from another: short strings copy the in-place buffer, longer ones get storage rounded up
// to a multiple of 16 characters minus one.
// 0x0000000140B46FA0
String_140B46FA0::String_140B46FA0(const String_140B46FA0& o) : nSize(0), nCapacity(0)
{
    unsigned long long nSourceSize = o.nSize;
    const char* pSource = o.Data();
    if (nSourceSize < 16)
    {
        std::char_traits<char>::copy(aBuffer, pSource, 16);
        nSize = nSourceSize;
        nCapacity = 15;
        return;
    }
    unsigned long long nNewCapacity = nSourceSize | 15;
    nNewCapacity = nNewCapacity > 0x7FFFFFFFFFFFFFFF ? 0x7FFFFFFFFFFFFFFF : nNewCapacity;
    char* pData = (char*)sub_0000000140752F30(nNewCapacity + 1);
    pPtr = pData;
    std::char_traits<char>::copy(pData, pSource, nSourceSize + 1);
    nSize = nSourceSize;
    nCapacity = nNewCapacity;
}
