typedef unsigned long long size_t;

// A stored entry: its value and its key bytes.
struct HashEntry_140B764E0
{
    char pad00[0x18];
    void* pValue;                           // 0x18
    size_t nKeySize;                        // 0x20
    unsigned char aKey[1];                  // 0x28
};

struct HashNode_140B764E0
{
    HashEntry_140B764E0* pEntry;            // 0x00
    void* p08;
    HashNode_140B764E0* pNext;              // 0x10
};

struct HashBucket_140B764E0
{
    HashNode_140B764E0* pHead;              // 0x00
    char pad08[0x18];
};

struct HashTable_140B764E0
{
    HashBucket_140B764E0* pBuckets;                                              // 0x00
    size_t (*pfnHash)(const void* pKey, size_t nKeySize, long long nBuckets);    // 0x08
    size_t (*pfnCompare)(const void* pKey, size_t nKeySize, const void* pOther, size_t nOtherSize);   // 0x10
    char pad18[8];
    int nBucketCount;                                                            // 0x20
};

static inline void* FindValue_140B764E0(HashTable_140B764E0* pTable, const void* pKey, size_t nKeySize)
{
    if (pTable)
    {
    HashBucket_140B764E0* pBucket = &pTable->pBuckets[pTable->pfnHash(pKey, nKeySize, pTable->nBucketCount)];
    for (HashNode_140B764E0* pNode = pBucket->pHead; pNode; pNode = pNode->pNext)
    {
        HashEntry_140B764E0* pEntry = pNode->pEntry;
        if (pTable->pfnCompare(pEntry->aKey, pEntry->nKeySize, pKey, nKeySize))
            return pEntry->pValue;
    }
    }
    return nullptr;
}

// Looks up the value stored under a 64-bit key (-1 is never stored).
// 0x140B764E0
void* sub_0000000140B764E0(HashTable_140B764E0* pTable, long long nKey)
{
    if (nKey != -1)
        return FindValue_140B764E0(pTable, &nKey, sizeof(nKey));
    return nullptr;
}
