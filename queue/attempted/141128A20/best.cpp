extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }

    void Erase(unsigned long long nPos, unsigned long long nCount = ~0ull)
    {
        const unsigned long long nAvailable = nSize - nPos;
        nCount = nCount < nAvailable ? nCount : nAvailable;
        if (nCount)
        {
            unsigned long long nNewSize = nSize - nCount;
            unsigned long long nTail = nNewSize - nPos;
            if (nTail)
                memcpy(pData + nPos, pData + nCount + nPos, nTail);
            pData[nNewSize] = '\0';
            nSize = nNewSize;
        }
    }
};

String_140035890* sub_0000000140095AF0(String_140035890* pString, unsigned long long nCount, char chFill);   // 0x0000000140095AF0

inline void Resize_141128A20(String_140035890* pString, unsigned long long nNewSize)
{
    if (nNewSize < pString->nSize)
        pString->Erase(nNewSize, pString->nSize);
    else
        sub_0000000140095AF0(pString, nNewSize - pString->nSize, '\0');
}

struct Source_141128A20
{
    void* p00;                              // 0x00
    unsigned long long nCount;              // 0x08
};

bool sub_0000000141128880(Source_141128A20* pSource, char* pBuffer, unsigned long long* pSize);   // 0x0000000141128880

// Writes the source's text into the string: room for four bytes per element first, then trimmed to what 0x141128880
// wrote. False when that fails.
// 0x0000000141128A20
bool sub_0000000141128A20(Source_141128A20* pSource, String_140035890* pText)
{
    pText->Clear();
    sub_0000000140095AF0(pText, pSource->nCount * 4, '\0');
    unsigned long long nSize = 0;
    if (!sub_0000000141128880(pSource, pText->pData, &nSize))
        return false;
    Resize_141128A20(pText, nSize);
    return true;
}
