// Finds the value stored under one type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is taken to be present: running off the chain is not handled.
struct HashNode_140C20BA0
{
    HashNode_140C20BA0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct HashMap_140C20BA0
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140C20BA0** ppBuckets;         // 0x40
};

extern unsigned long long g_000000014199D2A8;   // 0x000000014199D2A8

inline unsigned long long HashKey_140C20BA0(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// 0x0000000140C20BA0
void* sub_0000000140C20BA0(const HashMap_140C20BA0* pMap)
{
    const unsigned long long nKey = g_000000014199D2A8;
    HashNode_140C20BA0* pNode = pMap->ppBuckets[HashKey_140C20BA0(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}
