// Sets a string to formatted text: measures it with a counting writer, sizes the string, formats in place. A null
// format or a failed count leaves the string empty.
typedef char* va_list_14005EDE0;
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
inline int Count_14005EF90(const char* szFormat, void* pArgs)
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
        char* pEnd = writer.pCursor;
        if (writer.nCount >= writer.nCapacity)
            pEnd = writer.pBegin + (writer.nCapacity - 1);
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
// 0x000000014005EF90
String_14005CEC0* sub_000000014005EF90(String_14005CEC0* pThis, const char* szFormat, va_list_14005EDE0 args)
// iblis: differs returns the string, which callers declared as void ignore
{
    int nLength = Count_14005EF90(szFormat, args);
    long long nSize;
    if (nLength >= 0)
    {
        nSize = nLength;
        sub_000000014005CEC0(pThis, nSize);
        sub_0000000140BC6AA0(pThis->pData, nLength + 1, szFormat, args);
        pThis->pData[nSize] = 0;
    }
    else
    {
        nSize = 0;
        pThis->pData[0] = 0;
    }
    pThis->nSize = nSize;
    return pThis;
}
