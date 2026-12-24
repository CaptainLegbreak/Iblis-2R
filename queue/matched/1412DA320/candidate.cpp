struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ILock_1412DA320
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_1412DA320
{
    HashNode_1412DA320* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_1412DA320
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1412DA320** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_1412DA320(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_1412DA320
{
    ILock_1412DA320* pLock;
    explicit LockGuard_1412DA320(ILock_1412DA320* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_1412DA320() { pLock->Unlock(); }
};

struct Registry_1412DA320
{
    char unk00[0x8];
    ILock_1412DA320* pLock;                 // 0x8
    char unk28[0x20];
    HashTable_1412DA320 tTable;             // 0x30
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x00000001412DA320
void sub_00000001412DA320(Registry_1412DA320* pThis, unsigned long long nKey)
{
    LockGuard_1412DA320 tGuard(pThis->pLock);
    HashTable_1412DA320* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_1412DA320** ppLink = &pTable->ppBuckets[HashKey_1412DA320(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_1412DA320* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_1412DA320* pNode = *ppLink;
        if (pNode)
        {
            HashNode_1412DA320* pNext = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
