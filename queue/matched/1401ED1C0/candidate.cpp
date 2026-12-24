// 0x00000001401ED1C0  erases the characters [pFirst, pLast) of a string and returns pFirst


#include <cstring>

struct sub_00000001401ED1C0_String
{
    char* pData;                    // 0x00
    unsigned long long nLength;     // 0x08
};

// 0x00000001401ED1C0
char* sub_00000001401ED1C0(sub_00000001401ED1C0_String* pString, char* pFirst, char* pLast)
{
    unsigned long long nOffset = pFirst - pString->pData;
    unsigned long long nAvail = pString->nLength - nOffset;
    unsigned long long nCount = pLast - pFirst < nAvail ? pLast - pFirst : nAvail;
    if (nCount != 0)
    {
        unsigned long long nNewLength = pString->nLength - nCount;
        unsigned long long nMove = nNewLength - nOffset;
        if (nMove != 0)
        {
            memcpy(pFirst, pString->pData + nCount + nOffset, nMove);
        }
        pString->pData[nNewLength] = 0;
        pString->nLength = nNewLength;
    }
    return pFirst;
}
