// 0x0000000140065CA0  formats into a caller's 61-character buffer through a counting writer; returns the full
// formatted length, or -1 when the buffer or the format is missing. The text is always terminated.

typedef char* va_list_140065CA0;
extern "C" void __cdecl __va_start(va_list_140065CA0*, ...);
#pragma intrinsic(__va_start)

struct CountingWriter_140065CA0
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

// 0x0000000140065CA0
int sub_0000000140065CA0(char* szBuffer, const char* szFormat, ...)
{
    va_list_140065CA0 pArgs;
    __va_start(&pArgs, szFormat);
    if (szFormat == nullptr || szBuffer == nullptr)
        return -1;
    CountingWriter_140065CA0 writer;
    writer.pBegin = szBuffer;
    writer.pVtbl = g_000000014169BD68;
    writer.pCursor = szBuffer;
    writer.nCapacity = 0x3D;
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
