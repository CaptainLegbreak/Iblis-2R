// 0x00000001400A3B10  formats into a caller's 128-character buffer through a counting writer; returns the full
// formatted length, or -1 when the buffer or the format is missing. The text is always terminated.

typedef char* va_list_1400A3B10;
extern "C" void __cdecl __va_start(va_list_1400A3B10*, ...);
#pragma intrinsic(__va_start)

struct CountingWriter_1400A3B10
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

// 0x00000001400A3B10
int sub_00000001400A3B10(char* szBuffer, const char* szFormat, ...)
{
    va_list_1400A3B10 pArgs;
    __va_start(&pArgs, szFormat);
    if (szFormat == nullptr || szBuffer == nullptr)
        return -1;
    CountingWriter_1400A3B10 writer;
    writer.pBegin = szBuffer;
    writer.pVtbl = g_0000000141789010;
    writer.pCursor = szBuffer;
    writer.nCapacity = 0x80;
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
