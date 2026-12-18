// 0x00000001401E8B50  D2Client\src\UI\Widgets\HireablesPanel.cpp
// D2R-only (hireables panel). Appends a C string to a growable string. The source may lie inside the string
// itself, so its offset is taken before the buffer can move.

typedef unsigned long long size_t;

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660
extern "C" size_t __cdecl strlen(const char* szText);
#pragma intrinsic(memcpy, strlen)

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
};

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210

// 0x00000001401E8B50
LootFilterString* sub_00000001401E8B50_AppendText(LootFilterString* pString, const char* szText)
{
    size_t nLength;
    if (*szText)
    {
        nLength = strlen(szText);
    }
    else
    {
        nLength = 0;
    }

    const size_t nNewLength = pString->nLength + nLength;
    const size_t nOffset = szText - pString->pData;
    sub_0000000140076210_Reserve(pString, nNewLength);

    char* pBuffer = pString->pData;
    const size_t nOldLength = pString->nLength;
    if (nOffset < nOldLength)
    {
        if (nLength)
        {
            memmove(pBuffer + nOldLength, pBuffer + nOffset, nLength);
        }
    }
    else
    {
        if (nLength)
        {
            memcpy(pBuffer + nOldLength, szText, nLength);
        }
    }

    pString->pData[nNewLength] = '\0';
    pString->nLength = nNewLength;
    return pString;
}
