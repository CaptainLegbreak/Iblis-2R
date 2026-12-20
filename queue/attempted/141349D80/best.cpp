// blz chained_hash_table<unsigned long long key>::find, returning an iterator {node, bucket, bucket end}.

struct HashNode_141349D80
{
    HashNode_141349D80* pNext;              // 0x00
    void* pUnk08;                           // 0x08
    unsigned long long nKey;                // 0x10
};

struct HashIterator_141349D80
{
    HashNode_141349D80* pNode;              // 0x00
    HashNode_141349D80** ppBucket;          // 0x08
    HashNode_141349D80** ppBucketEnd;       // 0x10

    HashIterator_141349D80(HashNode_141349D80* node, HashNode_141349D80** bucket, HashNode_141349D80** end)
    {
        pNode = node;
        ppBucketEnd = end;
        ppBucket = bucket;
    }
};

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashTable_141349D80
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_141349D80** ppBuckets;         // 0x08

    HashIterator_141349D80 end() const
    {
        return HashIterator_141349D80(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount);
    }

    HashIterator_141349D80 find(const unsigned long long& key) const;
};

// 0x0000000141349D80
HashIterator_141349D80 HashTable_141349D80::find(const unsigned long long& key) const
{
    if (!ppBuckets)
        return end();
    const unsigned long long nIndex = HashKey(key) & (nBucketCount - 1);
    HashNode_141349D80** ppSlot = &ppBuckets[nIndex];
    for (HashNode_141349D80* pNode = *ppSlot; pNode && key != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    HashNode_141349D80* pFound = *ppSlot;
    return HashIterator_141349D80(pFound, ppBuckets + (pFound ? nIndex : nBucketCount), ppBuckets + nBucketCount);
}
