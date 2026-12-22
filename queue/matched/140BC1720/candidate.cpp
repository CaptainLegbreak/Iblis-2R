extern void* g_0000000141789000[];   // 0x0000000141789000
extern void* g_0000000141789020[];   // 0x0000000141789020

struct Array_A2CEF0{unsigned short*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_0000000140A2CEF0(Array_A2CEF0*self,unsigned long long required); // 0x0000000140A2CEF0

struct WideWriter_140BC5650
{
    void** pVtbl;                                   // 0x00
    wchar_t* pBegin;                                   // 0x08
    wchar_t* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};

// Writer that only counts the characters the formatter produces.
struct CountingWriter_0000000140BC1690
{
    void** pVtbl;                           // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_0000000140BC2710(const wchar_t* pFormat, void* pArgs, void* pContext, WideWriter_140BC5650* pWriter);   // 0x0000000140BC2710

// The wide twin of 0x140BC1810: formats into a fixed buffer, truncating to fit and always terminating.
inline int FormatTo_140BC1720(wchar_t* pBuffer, unsigned long long nSize, const wchar_t* pFormat, void* pArgs)
{
    if (!pBuffer || !pFormat || !nSize)
        return -1;
    WideWriter_140BC5650 tWriter;
    tWriter.pVtbl = g_0000000141789000;
    tWriter.pBegin = pBuffer;
    tWriter.pCursor = pBuffer;
    tWriter.nCapacity = nSize;
    sub_0000000140BC2710(pFormat, pArgs, 0, &tWriter);
    wchar_t* pEnd = tWriter.pCursor;
    unsigned long long nLength = pEnd - tWriter.pBegin;
    if (nLength >= tWriter.nCapacity)
    {
        pEnd = tWriter.pBegin + tWriter.nCapacity - 1;
        nLength = tWriter.nCapacity - 1;
    }
    *pEnd = 0;
    return (int)nLength;
}

// Formats into the wide string: counts the length first, reserves it, then formats into the storage.
// 0x0000000140BC1720
void sub_0000000140BC1720(Array_A2CEF0* pString, const wchar_t* pFormat, void* pArgs)
{
    long long nLength;
    {
        CountingWriter_0000000140BC1690 tCounter;
        tCounter.pVtbl = g_0000000141789020;
        tCounter.nCount = 0;
        sub_0000000140BC2710(pFormat, pArgs, 0, (WideWriter_140BC5650*)&tCounter);
        nLength = (int)tCounter.nCount;
    }
    sub_0000000140A2CEF0(pString, nLength);
    FormatTo_140BC1720((wchar_t*)pString->data, nLength + 1, pFormat, pArgs);
    pString->data[nLength] = 0;
    pString->size = nLength;
}
