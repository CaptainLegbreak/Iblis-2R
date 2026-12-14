extern void* g_0000000141789020[];   // 0x0000000141789020

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct BufferWriter_140BC1810
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

// Writer that only counts the characters the formatter produces.
struct CountingWriter_0000000140BC1690
{
    void** pVtbl;                           // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0
void sub_0000000140BC1A40(const char* pFormat, void* pArgs, void* pContext, BufferWriter_140BC1810* pWriter);   // 0x0000000140BC1A40
int sub_0000000140BC1810(char* pBuffer, unsigned long long nSize, const char* pFormat, void* pArgs);   // 0x0000000140BC1810

// Formats into the string: counts the length first, reserves it, then formats into the storage.
// 0x0000000140BC1690
void sub_0000000140BC1690(String_140035890* pString, const char* pFormat, void* pArgs)
{
    CountingWriter_0000000140BC1690 tCounter;
    tCounter.pVtbl = g_0000000141789020;
    tCounter.nCount = 0;
    sub_0000000140BC1A40(pFormat, pArgs, 0, (BufferWriter_140BC1810*)&tCounter);
    long long nLength = (int)tCounter.nCount;
    sub_000000014005CEC0(pString, nLength);
    sub_0000000140BC1810(pString->pData, nLength + 1, pFormat, pArgs);
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
}
