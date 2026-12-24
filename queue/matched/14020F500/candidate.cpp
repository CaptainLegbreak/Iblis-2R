// 0x000000014020F500: applies each 8-byte entry of the list to the stat list through sub_14020E2F0, with the kind byte.

struct Entry_14020F500
{
    unsigned short nFirst;                  // 0x00
    unsigned short nSecond;                 // 0x02
    int nValue;                             // 0x04
};

struct List_14020F500
{
    char aUnk00[0x30];
    Entry_14020F500* pEntries;              // 0x30
    unsigned long long nCount;              // 0x38
};

struct StatList;
void AddStat(unsigned char nKind, StatList* pTarget, int nSecond, int nValue, unsigned short nFirst);   // 0x000000014020E2F0

// 0x000000014020F500
void sub_000000014020F500(unsigned char nKind, StatList* pTarget, List_14020F500* pList)
{
    if (!pTarget || !pList)
        return;
    for (Entry_14020F500* pEntry = pList->pEntries, *pEnd = pList->pEntries + pList->nCount; pEntry != pEnd; ++pEntry)
        AddStat(nKind, pTarget, pEntry->nSecond, pEntry->nValue, pEntry->nFirst);
}
