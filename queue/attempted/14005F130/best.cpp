extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

// Appends nLength characters, which may lie inside the string's own buffer, and keeps the text terminated.
// 0x000000014005F130
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength)
{
    unsigned long long nOffset = pText - pString->pData;
    unsigned long long nNewSize = pString->nSize + nLength;
    sub_000000014005CEC0(pString, nNewSize);
    char* pData = pString->pData;
    unsigned long long nSize = pString->nSize;
    if (nLength != 0)
    {
        if (nOffset < nSize)
            memmove(pData + nSize, pData + nOffset, nLength);
        else
            memcpy(pData + nSize, pText, nLength);
    }
    pString->pData[nNewSize] = 0;
    pString->nSize = nNewSize;
    return pString;
}
