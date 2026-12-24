struct Array_A2CEF0{unsigned short*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001409BA2E0(Array_A2CEF0* self, unsigned long long required);   // 0x00000001409BA2E0

struct WideBuffer_1413AFD20
{
    void* pVtbl;
    wchar_t* pGetBase;                  // 0x08
    wchar_t* pGetPtr;                   // 0x10
    wchar_t* pGetEnd;                   // 0x18
    wchar_t* pPutBase;                  // 0x20
    wchar_t* pPutPtr;                   // 0x28
    wchar_t* pPutEnd;                   // 0x30
    Array_A2CEF0 tText;                 // 0x38
    char pad0x50[0x70 - 0x50];
    int nMode;                          // 0x70

    unsigned short sub_00000001413AFD20(unsigned short nChar);

    void SetG(wchar_t* pBase, wchar_t* pPtr, wchar_t* pEnd)
    {
        pGetBase = pBase;
        pGetPtr = pPtr;
        pGetEnd = pEnd;
    }
    void SetP(wchar_t* pBase, wchar_t* pPtr, wchar_t* pEnd)
    {
        pPutBase = pBase;
        pPutPtr = pPtr;
        pPutEnd = pEnd;
    }
};

// Wide string buffer overflow: appends the character to the text (after extending the text to what has been written)
// and points the read and write areas at the grown text again; eof is passed through.
// 0x00000001413AFD20
unsigned short WideBuffer_1413AFD20::sub_00000001413AFD20(unsigned short nChar)
{
    if (nChar == 0xFFFF)
        return nChar;
    const unsigned long long nWritten = pPutPtr - pPutBase;
    if (nWritten > tText.size)
    {
        tText.data[nWritten] = 0;
        tText.size = nWritten;
    }
    unsigned long long nSize = tText.size + 1;
    sub_00000001409BA2E0(&tText, nSize);
    tText.data[tText.size] = nChar;
    tText.data[nSize] = 0;
    tText.size = nSize;
    const long long nPut = (pPutPtr + 1) - pPutBase;
    const long long nGet = pGetPtr - pGetBase;
    if (nMode & 8)
        SetG((wchar_t*)tText.data, (wchar_t*)tText.data + nGet, (wchar_t*)tText.data + tText.size);
    else
        SetG(nullptr, nullptr, nullptr);
    if (nMode & 0x10)
        SetP((wchar_t*)tText.data, (wchar_t*)tText.data + nPut, (wchar_t*)tText.data + tText.capacity);
    else
        SetP(nullptr, nullptr, nullptr);
    return nChar;
}
