struct Map_140B650A0
{
    unsigned int* pBuckets;                          // 0x00
    unsigned long long* pKeys;              // 0x08
    unsigned int* pNext;                             // 0x10
    void* unk0x18;
    unsigned int nBuckets;                  // 0x20

    static unsigned int Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return (unsigned int)k;
    }

    unsigned int Find(unsigned long long nKey) const
    {
        unsigned int nHash = Hash(nKey);
        if (!pBuckets)
            return 0xFFFFFFFF;
        unsigned int nIndex = pBuckets[nHash & (nBuckets - 1)];
        while (nIndex != 0xFFFFFFFF && pKeys[nIndex] != nKey)
            nIndex = pNext[nIndex];
        return nIndex;
    }
};

struct Owner_140B650A0
{
    char unk0x00[0x308];
    Map_140B650A0* pMap;                    // 0x308
};

// 0x0000000140B650A0
bool sub_0000000140B650A0(const Owner_140B650A0* pOwner, unsigned long long nKey)
{
    if (pOwner->pMap)
        return pOwner->pMap->Find(nKey) != 0xFFFFFFFF;
    return false;
}
