int sub_0000000140BC6020(const char* pLeft, const char* pRight, unsigned long long nLength);   // 0x0000000140BC6020

struct Entry_140C532D0
{
    unsigned long long nOrder;              // 0x000
    char pad008[8];
    const char* pName;                      // 0x010
    char pad018[0x60 - 0x18];
    bool bHasName;                          // 0x060
    char pad061[0xC0 - 0x61];
    unsigned long long nNameLength;         // 0x0C0
    char pad0C8[0x220 - 0xC8];
    bool bEngaged;                          // 0x220
    char pad221[7];
};
struct Table_140C532D0
{
    char pad0[0x18];
    Entry_140C532D0* pEntries;              // 0x18
};
struct Sorter_140C532D0
{
    void* pVtbl;
    Table_140C532D0* pTable;                // 0x08

    int sub_0000000140C532D0(const unsigned long long& nLeft, const unsigned long long& nRight);
};

// Three-way compare (0 less, 1 equal, 2 greater) of two entries by name, then by order.
inline int CompareNames_140C532D0(const Entry_140C532D0& tLeft, const Entry_140C532D0& tRight)
{
    if (!tRight.bEngaged || !tRight.bHasName)
        return 0;
    int nResult = (int)tLeft.nNameLength - (int)tRight.nNameLength;
    if (!nResult)
        nResult = sub_0000000140BC6020(tLeft.pName, tRight.pName, tRight.nNameLength);
    if (nResult < 0)
        return -1;
    return nResult != 0 ? 2 : 1;
}

// 0x0000000140C532D0
int Sorter_140C532D0::sub_0000000140C532D0(const unsigned long long& nLeft, const unsigned long long& nRight)
{
    Entry_140C532D0* pEntries = pTable->pEntries;
    const Entry_140C532D0& tLeft = pEntries[nLeft];
    unsigned long long nRightIndex = nRight;
    if (!tLeft.bEngaged || !tLeft.bHasName)
        return 2;
    const Entry_140C532D0& tRight = pEntries[nRightIndex];
    int nResult = CompareNames_140C532D0(tLeft, tRight);
    if (nResult < 0)
        return 0;
    if (nResult != 1)
        return nResult;
    if (!tRight.bEngaged || tLeft.nOrder < tRight.nOrder)
        return 0;
    return tLeft.nOrder != tRight.nOrder ? 2 : 1;
}
