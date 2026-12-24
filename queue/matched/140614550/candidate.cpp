
#include <cstring>

struct Panel_140614550
{
    unsigned char aUnknown[0x558];
    const char* pText;                      // 0x558
    unsigned char aPad[0xF43 - 0x560];
    char szText[0xFF];                      // 0xF43
};

bool sub_0000000140614360(Panel_140614550* pThis, const char* pText);   // 0x0000000140614360
void sub_00000001406145D0(Panel_140614550* pThis);   // 0x00000001406145D0
// iblis: differs the tree types this as Panel* or char*; here it is the panel this function updates

// Copies at most nSize - 1 characters of pSource and terminates the copy.
inline void CopyText_140614550(char* pDest, const char* pSource, unsigned long long nSize)
{
    const char* pEnd = pSource + nSize;
    const char* p = pSource;
    while (p < pEnd && *p)
        ++p;
    unsigned long long nLength = p - pSource;
    unsigned long long nCount = nLength < nSize - 1 ? nLength : nSize - 1;
    memcpy(pDest, pSource, nCount);
    pDest[nCount] = 0;
}

// Refreshes the panel when 0x140614360 accepts its text; otherwise copies at most 254 characters of the text into
// the panel's own buffer.
// 0x0000000140614550
void sub_0000000140614550(Panel_140614550* pThis)
{
    if (sub_0000000140614360(pThis, pThis->pText))
    {
        sub_00000001406145D0(pThis);
        return;
    }
    CopyText_140614550(pThis->szText, pThis->pText, sizeof(pThis->szText));
}
