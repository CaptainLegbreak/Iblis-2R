// 0x00000001400ACE70

struct HashNode_1400ACF00 {
    HashNode_1400ACF00* pNext;   // 0x00
    int nKey;                    // 0x08
    int nValue;                  // 0x0C
};

struct HashTable_1400ACF00 {
    unsigned long long nBuckets;      // 0x00
    HashNode_1400ACF00** ppBuckets;   // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_1400ACF00* Find(int nKey) const
    {
        if (!ppBuckets)
            return 0;
        HashNode_1400ACF00** ppSlot = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (HashNode_1400ACF00* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern HashTable_1400ACF00 g_00000001419D4C30;   // 0x00000001419D4C30

// Returns whether the hash table holds an entry for the key.
// 0x00000001400ACE70
bool sub_00000001400ACE70(int nKey)
{
    return g_00000001419D4C30.Find(nKey) != 0;
}
