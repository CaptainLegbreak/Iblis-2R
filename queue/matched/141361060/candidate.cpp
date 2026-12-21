struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_141361060
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_141361060
{
    HashNode_141361060* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_141361060
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_141361060** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_141361060(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_141361060
{
    ILock_141361060* pLock;
    explicit LockGuard_141361060(ILock_141361060* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_141361060() { pLock->Unlock(); }
};

struct Registry_141361060
{
    char unk00[0x20];
    ILock_141361060* pLock;                 // 0x20
    char unk28[0x30];
    HashTable_141361060 tTable;             // 0x58
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x0000000141361060
void sub_0000000141361060(Registry_141361060* pThis, unsigned long long nKey)
{
    LockGuard_141361060 tGuard(pThis->pLock);
    HashTable_141361060* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_141361060** ppLink = &pTable->ppBuckets[HashKey_141361060(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_141361060* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_141361060* pNode = *ppLink;
        if (pNode)
        {
            HashNode_141361060* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
