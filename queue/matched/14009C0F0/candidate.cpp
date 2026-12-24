// 0x000000014009C0F0

struct HashNode_14009C180 {
    HashNode_14009C180* pNext;   // 0x00
    int nKey;                    // 0x08
    int nValue;                  // 0x0C
};

struct HashTable_14009C180 {
    unsigned long long nBuckets;      // 0x00
    HashNode_14009C180** ppBuckets;   // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_14009C180* Find(int nKey) const
    {
        if (!ppBuckets)
            return 0;
        HashNode_14009C180** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (HashNode_14009C180* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern HashTable_14009C180 g_00000001418E5C50;   // 0x00000001418E5C50

// Returns whether the hash table holds an entry for the key.
// 0x000000014009C0F0
bool sub_000000014009C0F0(int nKey)
{
    return g_00000001418E5C50.Find(nKey) != 0;
}
