extern void* g_000000014169BD78[];   // 0x000000014169BD78

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct BufferWriter_140B474D0
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

// Writer that only counts the characters the formatter produces.
struct CountingWriter_0000000140B47350
{
    void** pVtbl;                           // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140B47700(const char* pFormat, void* pArgs, void* pContext, BufferWriter_140B474D0* pWriter);   // 0x0000000140B47700
int sub_0000000140B474D0(char* pBuffer, unsigned long long nSize, const char* pFormat, void* pArgs);   // 0x0000000140B474D0

// Formats into the string: counts the length first, reserves it, then formats into the storage.
// 0x0000000140B47350
void sub_0000000140B47350(String_1400357E0* pString, const char* pFormat, void* pArgs)
{
    CountingWriter_0000000140B47350 tCounter;
    tCounter.pVtbl = g_000000014169BD78;
    tCounter.nCount = 0;
    sub_0000000140B47700(pFormat, pArgs, 0, (BufferWriter_140B474D0*)&tCounter);
    long long nLength = (int)tCounter.nCount;
    pString->reserve(nLength);
    sub_0000000140B474D0(pString->pData, nLength + 1, pFormat, pArgs);
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
}
