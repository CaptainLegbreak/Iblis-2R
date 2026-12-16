// 0x000000014005CDA0  builds a string in place from nLength characters at pText (local buffer first, grown as needed)

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

// 0x000000014005CDA0
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
    sub_000000014005CEC0(pString, nLength);
    if (nLength != 0)
    {
        memcpy(pString->pData, pText, nLength);
    }
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
}
