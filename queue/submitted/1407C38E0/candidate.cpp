typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);

extern void* g_0000000141789010[];   // 0x0000000141789010

struct BufferWriter_140BC1810
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

// The counting writer: like 0x140BC1810's, plus the number of characters formatted.
struct CountingWriter_1407C38E0 : BufferWriter_140BC1810
{
    unsigned long long nCount;                      // 0x20
};

void sub_0000000140BC1A40(const char* pFormat, void* pArgs, void* pContext, BufferWriter_140BC1810* pWriter);   // 0x0000000140BC1A40

// Formats into a MAX_PATH buffer and terminates it; returns the formatted length, or -1 without a buffer or format.
// 0x00000001407C38E0
int sub_00000001407C38E0(char* pBuffer, const char* pFormat, ...)
{
    va_list args;
    __va_start(&args, pFormat);
    if (!pFormat || !pBuffer)
        return -1;
    CountingWriter_1407C38E0 tWriter;
    tWriter.pBegin = pBuffer;
    tWriter.pVtbl = g_0000000141789010;
    tWriter.pCursor = pBuffer;
    tWriter.nCapacity = 0x30C;
    tWriter.nCount = 0;
    sub_0000000140BC1A40(pFormat, args, 0, &tWriter);
    if (tWriter.nCapacity)
    {
        if (tWriter.nCount >= tWriter.nCapacity)
            tWriter.pCursor = tWriter.pBegin + tWriter.nCapacity - 1;
        *tWriter.pCursor = 0;
    }
    return (int)tWriter.nCount;
}
