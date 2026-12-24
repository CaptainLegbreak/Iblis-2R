// Sets a string to formatted text: measures it with a counting writer, sizes the string, formats in place. A null
// format or a failed count leaves the string empty.
typedef char* va_list_140084AD0;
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
inline int Count_1400851D0(const char* szFormat, void* pArgs)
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
        char* pEnd = writer.pCursor;
        if (writer.nCount >= writer.nCapacity)
            pEnd = writer.pBegin + (writer.nCapacity - 1);
        *pEnd = 0;
    }
    return (int)writer.nCount;
    }
    return -1;
}
struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0
// 0x00000001400851D0
String_14005CEA0* sub_00000001400851D0(String_14005CEA0* pThis, const char* szFormat, va_list_140084AD0 args)
// iblis: differs returns the string, which callers declared as void ignore
{
    int nLength = Count_1400851D0(szFormat, args);
    long long nSize;
    if (nLength >= 0)
    {
        nSize = nLength;
        sub_000000014005CEA0(pThis, nSize);
        sub_0000000140B4C700(pThis->pData, nLength + 1, szFormat, args);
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
