// Replaces every occurrence of one piece of text in a string with another, scanning on past each replacement.
struct String_1400B0D20
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
struct Text_1404C4530
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
unsigned long long sub_000000014005F220(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F220
String_1400B0D20* sub_00000001400B0D20(String_1400B0D20* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x00000001400B0D20

// 0x00000001404C4530
String_1400B0D20* sub_00000001404C4530(String_1400B0D20* pThis, const Text_1404C4530* pFind, const Text_1404C4530* pReplace)
{
    unsigned long long nFind = pFind->nSize;
    unsigned long long nPos = sub_000000014005F220(pThis->pData, pThis->nSize, pFind->pData, 0, nFind);
    if (nPos <= pThis->nSize)
    {
        unsigned long long nReplace = pReplace->nSize;
        do
        {
            sub_00000001400B0D20(pThis, nPos, nFind, pReplace->pData, nReplace);
            nReplace = pReplace->nSize;
            nFind = pFind->nSize;
            nPos = sub_000000014005F220(pThis->pData, pThis->nSize, pFind->pData, nPos + nReplace, nFind);
        } while (nPos <= pThis->nSize);
    }
    return pThis;
}
