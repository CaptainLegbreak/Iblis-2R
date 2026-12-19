struct Entry_140667550
{
    void* pUnknown;                             // 0x00
    const char* szName;                         // 0x08
};

struct Registry_140667550
{
    char unk0x00[0x58];
    Entry_140667550** ppEntries;                // 0x58
    unsigned long long nEntries;                // 0x60
};

// Byte-wise string compare: zero when equal.
__forceinline int CompareNames(const char* szLeft, const char* szRight)
{
    const unsigned char* pLeft = reinterpret_cast<const unsigned char*>(szLeft);
    const unsigned char* pRight = reinterpret_cast<const unsigned char*>(szRight);
    int nLeft = *pLeft++;
    int nRight = *pRight++;
    while (nRight && nLeft == nRight)
    {
        nLeft = *pLeft++;
        nRight = *pRight++;
    }
    return nLeft - nRight;
}

// Finds the entry whose name equals szName, or returns null.
// 0x0000000140667550
Entry_140667550* sub_0000000140667550(Registry_140667550* pRegistry, const char* szName)
{
    for (Entry_140667550** ppEntry = pRegistry->ppEntries; ppEntry != pRegistry->ppEntries + pRegistry->nEntries; ++ppEntry)
    {
        if (!CompareNames(szName, (*ppEntry)->szName))
            return *ppEntry;
    }
    return 0;
}
