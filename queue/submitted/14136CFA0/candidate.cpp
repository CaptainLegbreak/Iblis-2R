struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_14136CFA0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_14136CFA0
{
    HashNode_14136CFA0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_14136CFA0
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_14136CFA0** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_14136CFA0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_14136CFA0
{
    ILock_14136CFA0* pLock;
    explicit LockGuard_14136CFA0(ILock_14136CFA0* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_14136CFA0() { pLock->Unlock(); }
};

struct Registry_14136CFA0
{
    char unk00[0x20];
    ILock_14136CFA0* pLock;                 // 0x20
    char unk28[0x20];
    HashTable_14136CFA0 tTable;             // 0x48
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x000000014136CFA0
void sub_000000014136CFA0(Registry_14136CFA0* pThis, unsigned long long nKey)
{
    LockGuard_14136CFA0 tGuard(pThis->pLock);
    HashTable_14136CFA0* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_14136CFA0** ppLink = &pTable->ppBuckets[HashKey_14136CFA0(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_14136CFA0* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_14136CFA0* pNode = *ppLink;
        if (pNode)
        {
            HashNode_14136CFA0* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
