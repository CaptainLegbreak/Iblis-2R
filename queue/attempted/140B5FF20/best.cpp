struct Lookup_140B34440
{
    unsigned int nIndex;
    unsigned int* pLink;
};
struct Entry_140B34440
{
    unsigned long long nKey;
    unsigned long long nValue;
};
inline unsigned long long Mix_140B34440(unsigned long long h)
{
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    return (unsigned int)h ^ (h >> 33);
}
struct Map_140B34440
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B34440* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    char unk18[8];
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    Lookup_140B34440 sub_0000000140B34440(const unsigned long long& rKey);   // 0x0000000140B34440
    bool Erase(const unsigned long long& rKey);
};

// Removes the key; the last entry moves into the freed slot so the entries stay dense.
// 0x0000000140B5FF20
bool Map_140B34440::Erase(const unsigned long long& rKey)
{
    if (!pBuckets)
        return false;
    Lookup_140B34440 tFound = sub_0000000140B34440(rKey);
    unsigned int nIndex = tFound.nIndex;
    if (nIndex == -1u)
        return false;
    *tFound.pLink = pNext[nIndex];
    Entry_140B34440* pEntry = &pEntries[nIndex];
    unsigned int nLast = nCount - 1;
    nCount = nLast;
    if (nIndex != nLast)
    {
        unsigned long long nLastKey = pEntries[nLast].nKey;
        unsigned int* pLink = &pBuckets[Mix_140B34440(nLastKey) & (nBuckets - 1)];
        unsigned int n = *pLink;
        while (n != -1u && pEntries[n].nKey != nLastKey)
        {
            pLink = &pNext[n];
            n = *pLink;
        }
        pEntries[nIndex] = pEntries[nLast];
        *pLink = nIndex;
        pNext[nIndex] = pNext[nCount];
    }
    return true;
}
