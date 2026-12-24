extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_14007E1A0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};


// 0x000000014007E1A0
String_1400357E0* sub_000000014007E1A0(String_1400357E0* pString, const View_14007E1A0* pView)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
    unsigned long long nLength = pView->nLength;
    const char* pText = pView->pText;
    pString->nCapacity = 0x8000000000000010;
    pString->reserve(nLength);
    if (nLength != 0)
    {
        memcpy(pString->pData, pText, nLength);
    }
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
    return pString;
}
