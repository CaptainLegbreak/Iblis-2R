struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ILock_1412ECA10
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_1412ECA10
{
    HashNode_1412ECA10* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_1412ECA10
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1412ECA10** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_1412ECA10(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_1412ECA10
{
    ILock_1412ECA10* pLock;
    explicit LockGuard_1412ECA10(ILock_1412ECA10* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_1412ECA10() { pLock->Unlock(); }
};

struct Registry_1412ECA10
{
    char unk00[0x20];
    ILock_1412ECA10* pLock;                 // 0x20
    char unk28[0x1F8];
    HashTable_1412ECA10 tTable;             // 0x220
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x00000001412ECA10
void sub_00000001412ECA10(Registry_1412ECA10* pThis, unsigned long long nKey)
{
    LockGuard_1412ECA10 tGuard(pThis->pLock);
    HashTable_1412ECA10* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_1412ECA10** ppLink = &pTable->ppBuckets[HashKey_1412ECA10(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_1412ECA10* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_1412ECA10* pNode = *ppLink;
        if (pNode)
        {
            HashNode_1412ECA10* pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
