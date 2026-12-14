// Formats into a caller's 780-character buffer, truncating to fit and always terminating; returns the length written,
// or -1 when the buffer or the format is missing.
typedef char* va_list_140064500;
extern "C" void __cdecl __va_start(va_list_140064500*, ...);
#pragma intrinsic(__va_start)

extern void* g_0000000141789030[];   // 0x0000000141789030

struct BufferWriter_140BC1810
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

void sub_0000000140BC1A40(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140BC1810* pBuffer);   // 0x0000000140BC1A40

// 0x0000000140064500
int sub_0000000140064500(char* szBuffer, const char* szFormat, ...)
{
    va_list_140064500 pArgs;
    __va_start(&pArgs, szFormat);
    if (!szBuffer || !szFormat)
        return -1;
    BufferWriter_140BC1810 tWriter;
    tWriter.pVtbl = g_0000000141789030;
    tWriter.pBegin = szBuffer;
    tWriter.pCursor = szBuffer;
    tWriter.nCapacity = 0x30C;
    sub_0000000140BC1A40(szFormat, pArgs, 0, &tWriter);
    char* pEnd = tWriter.pCursor;
    unsigned long long nLength = pEnd - tWriter.pBegin;
    if (nLength >= tWriter.nCapacity)
    {
        pEnd = tWriter.pBegin + tWriter.nCapacity - 1;
        nLength = tWriter.nCapacity - 1;
    }
    *pEnd = 0;
    return (int)nLength;
}
