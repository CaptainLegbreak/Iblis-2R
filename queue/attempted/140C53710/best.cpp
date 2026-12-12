struct Entry_140C53710
{
    unsigned long long nKey;    // 0x000
    char pad8[0x220 - 0x8];
    bool bValid;            // 0x220
    char pad221[0x228 - 0x221];
};

struct Table_140C53710
{
    char pad0[0x18];
    Entry_140C53710* pEntries;  // 0x18
};

struct Sorter_140C53710
{
    char pad0[0x8];
    Table_140C53710* pTable;    // 0x08
};

inline int CompareKeys_140C53710(unsigned long long nA, unsigned long long nB)
{
    if (nA < nB)
        return 0;
    return (nA != nB) + 1;
}

// 0x0000000140C53710
int sub_0000000140C53710(Sorter_140C53710* pSorter, const long long* pLeft, const long long* pRight)
{
    Entry_140C53710* pEntries = pSorter->pTable->pEntries;
    Entry_140C53710* pA = &pEntries[*pLeft];
    if (!pA->bValid)
        return 2;
    Entry_140C53710* pB = &pEntries[*pRight];
    return pB->bValid ? CompareKeys_140C53710(pA->nKey, pB->nKey) : 0;
}
