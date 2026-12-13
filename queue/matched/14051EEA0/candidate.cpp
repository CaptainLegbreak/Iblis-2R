// Initialises a holder of eight entries: clears the header, constructs each entry, then points the cursor at the first.

struct D2Object14051EF00Strc
{
    unsigned char b0;                   // 0x00
    unsigned char b1;                   // 0x01
    unsigned char b2;                   // 0x02
    int n4;                             // 0x04
    int n8;                             // 0x08
    int nC;                             // 0x0C
};

struct Holder_14051EEA0
{
    int nCount;                                 // 0x00
    D2Object14051EF00Strc* pCurrent;            // 0x08
    int nIndex;                                 // 0x10
    int nUnk14;                                 // 0x14
    D2Object14051EF00Strc aEntries[8];          // 0x18
};

D2Object14051EF00Strc* sub_000000014051EF00(D2Object14051EF00Strc* pObject);   // 0x000000014051EF00

// 0x000000014051EEA0
Holder_14051EEA0* sub_000000014051EEA0(Holder_14051EEA0* pHolder)
{
    pHolder->nCount = 0;
    pHolder->pCurrent = nullptr;
    pHolder->nIndex = 0;
    D2Object14051EF00Strc* pEntry = pHolder->aEntries;
    unsigned long long n = 8;
    while (n--)
        sub_000000014051EF00(pEntry++);
    pHolder->pCurrent = pHolder->aEntries;
    return pHolder;
}
