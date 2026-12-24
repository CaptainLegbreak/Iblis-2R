typedef unsigned long long size_t;

// A stored entry: its value and its key bytes.
struct HashEntry_140AFC570
{
    char pad00[0x18];
    void* pValue;                           // 0x18
    size_t nKeySize;                        // 0x20
    unsigned char aKey[1];                  // 0x28
};

struct HashNode_140AFC570
{
    HashEntry_140AFC570* pEntry;            // 0x00
    void* p08;
    HashNode_140AFC570* pNext;              // 0x10
};

struct HashBucket_140AFC570
{
    HashNode_140AFC570* pHead;              // 0x00
    char pad08[0x18];
};

struct HashTable_140AFC570
{
    HashBucket_140AFC570* pBuckets;                                              // 0x00
    size_t (*pfnHash)(const void* pKey, size_t nKeySize, long long nBuckets);    // 0x08
    size_t (*pfnCompare)(const void* pKey, size_t nKeySize, const void* pOther, size_t nOtherSize);   // 0x10
    char pad18[8];
    int nBucketCount;                                                            // 0x20
};

static inline void* FindValue_140AFC570(HashTable_140AFC570* pTable, const void* pKey, size_t nKeySize)
{
    if (pTable)
    {
    HashBucket_140AFC570* pBucket = &pTable->pBuckets[pTable->pfnHash(pKey, nKeySize, pTable->nBucketCount)];
    for (HashNode_140AFC570* pNode = pBucket->pHead; pNode; pNode = pNode->pNext)
    {
        HashEntry_140AFC570* pEntry = pNode->pEntry;
        if (pTable->pfnCompare(pEntry->aKey, pEntry->nKeySize, pKey, nKeySize))
            return pEntry->pValue;
    }
    }
    return nullptr;
}

// Looks up the value stored under a 64-bit key (-1 is never stored).
// 0x140AFC570
void* sub_0000000140AFC570(HashTable_140AFC570* pTable, long long nKey)
{
    if (nKey != -1)
        return FindValue_140AFC570(pTable, &nKey, sizeof(nKey));
    return nullptr;
}
