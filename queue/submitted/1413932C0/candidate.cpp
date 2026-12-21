struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_1413932C0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_1413932C0
{
    HashNode_1413932C0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_1413932C0
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1413932C0** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_1413932C0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_1413932C0
{
    ILock_1413932C0* pLock;
    explicit LockGuard_1413932C0(ILock_1413932C0* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_1413932C0() { pLock->Unlock(); }
};

struct Registry_1413932C0
{
    char unk00[0x10];
    ILock_1413932C0* pLock;                 // 0x10
    char unk28[0x68];
    HashTable_1413932C0 tTable;             // 0x80
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x00000001413932C0
void sub_00000001413932C0(Registry_1413932C0* pThis, unsigned long long nKey)
{
    LockGuard_1413932C0 tGuard(pThis->pLock);
    HashTable_1413932C0* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_1413932C0** ppLink = &pTable->ppBuckets[HashKey_1413932C0(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_1413932C0* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_1413932C0* pNode = *ppLink;
        if (pNode)
        {
            HashNode_1413932C0* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
