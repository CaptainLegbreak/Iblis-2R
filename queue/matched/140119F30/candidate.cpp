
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

struct Owner_140119F30 {
    unsigned char pad00[0x98];
    HashTable_14009C180 tTable;   // 0x98
};

// Returns whether the owner's hash table holds an entry for the key.
// 0x0000000140119F30
bool sub_0000000140119F30(Owner_140119F30* pOwner, int nKey)
{
    return pOwner->tTable.Find(nKey) != 0;
}
