// Initialises a holder of eight entries: clears the header, constructs each entry, then points the cursor at the first.

struct D2Object1404B0BD0Strc
{
    unsigned char b0;                   // 0x00
    unsigned char b1;                   // 0x01
    unsigned char b2;                   // 0x02
    int n4;                             // 0x04
    int n8;                             // 0x08
    int nC;                             // 0x0C
};

struct Holder_1404B0B70
{
    int nCount;                                 // 0x00
    D2Object1404B0BD0Strc* pCurrent;            // 0x08
    int nIndex;                                 // 0x10
    int nUnk14;                                 // 0x14
    D2Object1404B0BD0Strc aEntries[8];          // 0x18
};

D2Object1404B0BD0Strc* sub_00000001404B0BD0(D2Object1404B0BD0Strc* pObject);   // 0x00000001404B0BD0

// 0x00000001404B0B70
Holder_1404B0B70* sub_00000001404B0B70(Holder_1404B0B70* pHolder)
{
    pHolder->nCount = 0;
    pHolder->pCurrent = nullptr;
    pHolder->nIndex = 0;
    D2Object1404B0BD0Strc* pEntry = pHolder->aEntries;
    unsigned long long n = 8;
    while (n--)
        sub_00000001404B0BD0(pEntry++);
    pHolder->pCurrent = pHolder->aEntries;
    return pHolder;
}
