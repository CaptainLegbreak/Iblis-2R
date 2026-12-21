struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_141386B10
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_141386B10
{
    HashNode_141386B10* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_141386B10
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_141386B10** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_141386B10(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_141386B10
{
    ILock_141386B10* pLock;
    explicit LockGuard_141386B10(ILock_141386B10* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_141386B10() { pLock->Unlock(); }
};

struct Registry_141386B10
{
    char unk00[0x40];
    ILock_141386B10* pLock;                 // 0x40
    char unk28[0x20];
    HashTable_141386B10 tTable;             // 0x68
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x0000000141386B10
void sub_0000000141386B10(Registry_141386B10* pThis, unsigned long long nKey)
{
    LockGuard_141386B10 tGuard(pThis->pLock);
    HashTable_141386B10* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_141386B10** ppLink = &pTable->ppBuckets[HashKey_141386B10(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_141386B10* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_141386B10* pNode = *ppLink;
        if (pNode)
        {
            HashNode_141386B10* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
