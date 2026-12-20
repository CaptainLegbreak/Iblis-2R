struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct HashNode_14134A070
{
    HashNode_14134A070* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

struct HashTable_14134A070
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_14134A070** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_14134A070(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// Removes the entry for *pKey from a blz chained hash table and frees its node; returns 1 if one was removed, else 0.
// 0x000000014134A070
int sub_000000014134A070(HashTable_14134A070* pTable, const unsigned long long* pKey)
{
    if (!pTable->ppBuckets)
        return 0;
    unsigned long long nKey = *pKey;
    HashNode_14134A070** ppLink = &pTable->ppBuckets[HashKey_14134A070(nKey) & (pTable->nBucketCount - 1)];
    for (HashNode_14134A070* pIter = *ppLink; pIter; pIter = pIter->pNext)
    {
        if (nKey == pIter->nKey)
            break;
        ppLink = &pIter->pNext;
    }
    HashNode_14134A070* pNode = *ppLink;
    if (!pNode)
        return 0;
    HashNode_14134A070* pNext = pNode->pNext;
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --pTable->nSize;
    return 1;
}
