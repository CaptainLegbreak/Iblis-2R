struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ILock_141304430
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_141304430
{
    HashNode_141304430* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_141304430
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_141304430** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_141304430(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_141304430
{
    ILock_141304430* pLock;
    explicit LockGuard_141304430(ILock_141304430* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_141304430() { pLock->Unlock(); }
};

struct Registry_141304430
{
    char unk00[0x10];
    ILock_141304430* pLock;                 // 0x10
    char unk28[0x68];
    HashTable_141304430 tTable;             // 0x80
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x0000000141304430
void sub_0000000141304430(Registry_141304430* pThis, unsigned long long nKey)
{
    LockGuard_141304430 tGuard(pThis->pLock);
    HashTable_141304430* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_141304430** ppLink = &pTable->ppBuckets[HashKey_141304430(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_141304430* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_141304430* pNode = *ppLink;
        if (pNode)
        {
            HashNode_141304430* pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
