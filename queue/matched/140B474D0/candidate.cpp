extern void* g_000000014169BD98[];   // 0x000000014169BD98

struct BufferWriter_140B474D0
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

void sub_0000000140B47700(const char* pFormat, void* pArgs, void* pContext, BufferWriter_140B474D0* pWriter);   // 0x0000000140B47700

// Formats into a fixed buffer, truncating to fit and always terminating; returns the length written, or -1 for bad arguments.
// 0x0000000140B474D0
int sub_0000000140B474D0(char* pBuffer, unsigned long long nSize, const char* pFormat, void* pArgs)
{
    if (!pBuffer || !pFormat || !nSize)
        return -1;
    BufferWriter_140B474D0 tWriter;
    tWriter.pVtbl = g_000000014169BD98;
    tWriter.pBegin = pBuffer;
    tWriter.pCursor = pBuffer;
    tWriter.nCapacity = nSize;
    sub_0000000140B47700(pFormat, pArgs, 0, &tWriter);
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
