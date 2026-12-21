struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_14136F980
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_14136F980
{
    HashNode_14136F980* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_14136F980
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_14136F980** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_14136F980(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_14136F980
{
    ILock_14136F980* pLock;
    explicit LockGuard_14136F980(ILock_14136F980* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_14136F980() { pLock->Unlock(); }
};

struct Registry_14136F980
{
    char unk00[0x28];
    ILock_14136F980* pLock;                 // 0x28
    char unk28[0x10];
    HashTable_14136F980 tTable;             // 0x40
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x000000014136F980
void sub_000000014136F980(Registry_14136F980* pThis, unsigned long long nKey)
{
    LockGuard_14136F980 tGuard(pThis->pLock);
    HashTable_14136F980* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_14136F980** ppLink = &pTable->ppBuckets[HashKey_14136F980(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_14136F980* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_14136F980* pNode = *ppLink;
        if (pNode)
        {
            HashNode_14136F980* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
