extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct WideString_140A2CEF0
{
    wchar_t* pData;                 // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    wchar_t aBuffer[8];             // 0x18
};

void sub_0000000140A2CEF0(WideString_140A2CEF0* pString, unsigned long long nLength);   // 0x0000000140A2CEF0

// Builds a wide string in place from nLength characters at pText (local buffer first, grown as needed).
// 0x0000000140A2CBF0
void sub_0000000140A2CBF0(WideString_140A2CEF0* pString, const wchar_t* pText, unsigned long long nLength)
{
    pString->pData = pString->aBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
    sub_0000000140A2CEF0(pString, nLength);
    if (nLength != 0)
    {
        memcpy(pString->pData, pText, nLength * 2);
    }
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
}
