// Appends formatted text to a string: measures it with a counting writer, grows the string, formats in place.
typedef char* Args_14005EE10;
extern "C" void __cdecl __va_start(Args_14005EE10* pArgs, ...);
struct CountingWriter_140BC6AA0
{
    void** pVtbl;                   // 0x00
    char* pBegin;                   // 0x08
    char* pCursor;                  // 0x10
    unsigned long long nCapacity;   // 0x18
    unsigned long long nCount;      // 0x20
};
extern void* g_0000000141789010[];   // 0x0000000141789010
struct BufferWriter_140BC1810;
void sub_0000000140BC1A40(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140BC1810* pBuffer);   // 0x0000000140BC1A40
int sub_0000000140BC6AA0(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs);   // 0x0000000140BC6AA0
// Counts the formatted length with a writer that has no buffer.
inline int Count_14005EE10(const char* szFormat, void* pArgs)
{
    if (szFormat != nullptr)
    {
    CountingWriter_140BC6AA0 writer;
    writer.pVtbl = g_0000000141789010;
    writer.pBegin = nullptr;
    writer.pCursor = nullptr;
    writer.nCapacity = 0;
    writer.nCount = 0;
    sub_0000000140BC1A40(szFormat, pArgs, nullptr, (BufferWriter_140BC1810*)&writer);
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
struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// 0x000000014005EE10
String_14005CEC0* sub_000000014005EE10(String_14005CEC0* pString, const char* pFormat, ...)
{
    const char* pText = pFormat;
    Args_14005EE10 args;
    __va_start(&args, pFormat);
    long long nLength = Count_14005EE10(pText, args);
    unsigned long long nOld = pString->nSize;
    unsigned long long nNew = nOld + nLength;
    sub_000000014005CEC0(pString, nNew);
    sub_0000000140BC6AA0(pString->pData + nOld, nLength + 1, pText, args);
    pString->pData[nNew] = 0;
    pString->nSize = nNew;
    return pString;
}
