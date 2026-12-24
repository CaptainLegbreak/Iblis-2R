extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0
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

String_1400357E0* sub_00000001400852B0(String_1400357E0* pString, unsigned long long nCount, char chFill);   // 0x00000001400852B0

inline void Resize_1410A42F0(String_1400357E0* pString, unsigned long long nNewSize)
{
    if (nNewSize < pString->nSize)
        pString->Erase(nNewSize, pString->nSize);
    else
        sub_00000001400852B0(pString, nNewSize - pString->nSize, '\0');
}

struct Source_1410A42F0
{
    void* p00;                              // 0x00
    unsigned long long nCount;              // 0x08
};

bool sub_00000001410A4150(Source_1410A42F0* pSource, char* pBuffer, unsigned long long* pSize);   // 0x00000001410A4150

// Writes the source's text into the string: room for four bytes per element first, then trimmed to what 0x1410A4150
// wrote. False when that fails.
// 0x00000001410A42F0
bool sub_00000001410A42F0(Source_1410A42F0* pSource, String_1400357E0* pText)
{
    pText->Clear();
    sub_00000001400852B0(pText, pSource->nCount * 4, '\0');
    unsigned long long nSize = 0;
    if (!sub_00000001410A4150(pSource, pText->pData, &nSize))
        return false;
    Resize_1410A42F0(pText, nSize);
    return true;
}
