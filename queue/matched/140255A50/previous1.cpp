// 0x0000000140255A50: applies each 8-byte entry of the list to the stat list through sub_140254130, with the kind byte.

struct Entry_140255A50
{
    unsigned short nFirst;                  // 0x00
    unsigned short nSecond;                 // 0x02
    int nValue;                             // 0x04
};

struct List_140255A50
{
    char aUnk00[0x30];
    Entry_140255A50* pEntries;              // 0x30
    unsigned long long nCount;              // 0x38
};

struct StatList;
void sub_0000000140254130(unsigned char nKind, StatList* pTarget, int nSecond, int nValue, unsigned short nFirst);   // 0x0000000140254130

// 0x0000000140255A50
void sub_0000000140255A50(unsigned char nKind, StatList* pTarget, List_140255A50* pList)
{
    if (!pTarget || !pList)
        return;
    for (Entry_140255A50* pEntry = pList->pEntries, *pEnd = pList->pEntries + pList->nCount; pEntry != pEnd; ++pEntry)
        sub_0000000140254130(nKind, pTarget, pEntry->nSecond, pEntry->nValue, pEntry->nFirst);
}
