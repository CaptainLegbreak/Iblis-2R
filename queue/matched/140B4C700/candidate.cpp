// Formats into a caller's buffer of nSize characters through a counting writer; returns the full formatted length,
// or -1 when the format is missing or the buffer is missing but a size is given. The text is always terminated.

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

// 0x0000000140B4C700
int sub_0000000140B4C700(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs)
{
    if (szFormat == nullptr || (szBuffer == nullptr && nSize != 0))
        return -1;
    CountingWriter_140B4C700 writer;
    writer.pBegin = szBuffer;
    writer.pVtbl = g_000000014169BD68;
    writer.pCursor = szBuffer;
    writer.nCapacity = nSize;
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
