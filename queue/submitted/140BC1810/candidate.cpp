extern void* g_0000000141789030[];   // 0x0000000141789030

struct BufferWriter_140BC1810
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

void sub_0000000140BC1A40(const char* pFormat, void* pArgs, void* pContext, BufferWriter_140BC1810* pWriter);   // 0x0000000140BC1A40

// Formats into a fixed buffer, truncating to fit and always terminating; returns the length written, or -1 for bad arguments.
// 0x0000000140BC1810
int sub_0000000140BC1810(char* pBuffer, unsigned long long nSize, const char* pFormat, void* pArgs)
{
    if (!pBuffer || !pFormat || !nSize)
        return -1;
    BufferWriter_140BC1810 tWriter;
    tWriter.pVtbl = g_0000000141789030;
    tWriter.pBegin = pBuffer;
    tWriter.pCursor = pBuffer;
    tWriter.nCapacity = nSize;
    sub_0000000140BC1A40(pFormat, pArgs, 0, &tWriter);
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
