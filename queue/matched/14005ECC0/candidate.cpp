// Appends formatted text to a string: measures it with a counting writer, grows the string, formats in place.
typedef char* Args_14005ECC0;
extern "C" void __cdecl __va_start(Args_14005ECC0* pArgs, ...);
struct CountingWriter_140B4C700
{
    void** pVtbl;                   // 0x00
    char* pBegin;                   // 0x08
    char* pCursor;                  // 0x10
    unsigned long long nCapacity;   // 0x18
    unsigned long long nCount;      // 0x20
};
extern void* g_000000014169BD68[];   // 0x000000014169BD68
struct BufferWriter_140B474D0;
void sub_0000000140B47700(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140B474D0* pBuffer);   // 0x0000000140B47700
int sub_0000000140B4C700(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs);   // 0x0000000140B4C700
// Counts the formatted length with a writer that has no buffer.
inline int Count_14005ECC0(const char* szFormat, void* pArgs)
{
    if (szFormat != nullptr)
    {
    CountingWriter_140B4C700 writer;
    writer.pVtbl = g_000000014169BD68;
    writer.pBegin = nullptr;
    writer.pCursor = nullptr;
    writer.nCapacity = 0;
    writer.nCount = 0;
    sub_0000000140B47700(szFormat, pArgs, nullptr, (BufferWriter_140B474D0*)&writer);
    if (writer.nCapacity != 0)
    {
        char* pEnd;
        if (writer.nCount >= writer.nCapacity)
            pEnd = writer.pBegin + writer.nCapacity - 1;
        else
            pEnd = writer.pCursor;
        *pEnd = 0;
    }
    return (int)writer.nCount;
    }
    return -1;
}
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
// 0x000000014005ECC0
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...)
{
    const char* pText = pFormat;
    Args_14005ECC0 args;
    __va_start(&args, pFormat);
    long long nLength = Count_14005ECC0(pText, args);
    unsigned long long nOld = pString->nSize;
    unsigned long long nNew = nOld + nLength;
    pString->reserve(nNew);
    sub_0000000140B4C700(pString->pData + nOld, nLength + 1, pText, args);
    pString->pData[nNew] = 0;
    pString->nSize = nNew;
    return pString;
}
