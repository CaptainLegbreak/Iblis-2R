void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04

struct Entry_140BF31F0
{
    unsigned long long nFirst;                  // 0x00
    void* pFirst;                               // 0x08
    void* pSecond;                              // 0x10
    void* pThird;                               // 0x18
    unsigned long long nSecond;                 // 0x20
    char unk0x28[0x38];
};

struct Owner_140BF31F0
{
    char unk0x0000[0x46D0];
    Entry_140BF31F0 aEntries[1];                // 0x46D0
};

// Frees the three buffers of the first nEntries entries and clears their sizes; passes nResult through.
// 0x0000000140BF31F0
int sub_0000000140BF31F0(Owner_140BF31F0* pOwner, int nEntries, int nResult)
{
    Entry_140BF31F0* pEntry = pOwner->aEntries;
    for (int i = 0; i < nEntries; ++i, ++pEntry)
    {
        Entry_140BF31F0& entry = *pEntry;
        if (entry.pFirst)
        {
            sub_000000014157AA04(entry.pFirst);
            entry.pFirst = 0;
            entry.nFirst = 0;
        }
        if (entry.pSecond)
        {
            sub_000000014157AA04(entry.pSecond);
            entry.pSecond = 0;
            entry.nSecond = 0;
        }
        if (entry.pThird)
        {
            sub_000000014157AA04(entry.pThird);
            entry.pThird = 0;
        }
    }
    return nResult;
}
