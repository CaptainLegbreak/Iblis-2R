// Picks two strings for a (kind, b, c) combination from a primary table of rule entries,
// falling back to a second table for whichever string is still missing or empty.

#include <intrin.h>

struct Entry_14059ABB0
{
    unsigned int nMaskA;            // 0x00
    unsigned int nMaskB;            // 0x04
    unsigned int nMaskC;            // 0x08
    unsigned int n0C;
    const char* szFirst;            // 0x10
    unsigned long long nFirstLength; // 0x18
    char aPad20[0xC8 - 0x20];
    const char* szSecond;           // 0xC8
    unsigned long long nSecondLength; // 0xD0
    char aPadD8[0x118 - 0xD8];
};

struct Table_14059ABB0
{
    Entry_14059ABB0* pEntries;      // 0x00
    unsigned long long nCount;      // 0x08
    void* p10;
    const char* szFirst;            // 0x18
    char aPad20[0xD0 - 0x20];
    const char* szSecond;           // 0xD0
};

static __forceinline const Entry_14059ABB0* Find_14059ABB0(const Table_14059ABB0* pTable, int a, int b, int c)
{
    const Entry_14059ABB0* pEnd = pTable->pEntries + pTable->nCount;
    for (const Entry_14059ABB0* pEntry = pTable->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (_bittest((const long*)&pEntry->nMaskA, a) && _bittest((const long*)&pEntry->nMaskB, b) && _bittest((const long*)&pEntry->nMaskC, c))
            return pEntry;
    }
    return 0;
}

// 0x000000014059ABB0
void sub_000000014059ABB0(const Table_14059ABB0* pTable, const Table_14059ABB0* pFallback, int a, int b, int c, const char** pFirst, const char** pSecond)
{
    *pFirst = pTable->szFirst;
    *pSecond = pTable->szSecond;
    if (a == 13)
        a = 0;
    const Entry_14059ABB0* pEntry = Find_14059ABB0(pTable, a, b, c);
    if (pEntry)
    {
        if (pEntry->nFirstLength)
            *pFirst = pEntry->szFirst;
        if (pEntry->nSecondLength)
            *pSecond = pEntry->szSecond;
    }
    const char* szFirst = *pFirst;
    if (szFirst && *szFirst && *pSecond && **pSecond)
        return;

    const char* szFallbackFirst = pFallback->szFirst;
    const char* szFallbackSecond = pFallback->szSecond;
    pEntry = Find_14059ABB0(pFallback, a, b, c);
    if (pEntry)
    {
        if (pEntry->nFirstLength)
            szFallbackFirst = pEntry->szFirst;
        if (pEntry->nSecondLength)
            szFallbackSecond = pEntry->szSecond;
    }
    if (!szFirst || !*szFirst)
        *pFirst = szFallbackFirst;
    if (!*pSecond || !**pSecond)
        *pSecond = szFallbackSecond;
}
