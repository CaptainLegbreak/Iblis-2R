struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ILock_14137B260
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_14137B260
{
    HashNode_14137B260* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_14137B260
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_14137B260** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_14137B260(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_14137B260
{
    ILock_14137B260* pLock;
    explicit LockGuard_14137B260(ILock_14137B260* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_14137B260() { pLock->Unlock(); }
};

struct Registry_14137B260
{
    char unk00[0x20];
    ILock_14137B260* pLock;                 // 0x20
    char unk28[0x1F8];
    HashTable_14137B260 tTable;             // 0x220
};

// Under the registry's lock, removes the entry for nKey from its hash table (if present) and frees the node.
// 0x000000014137B260
void sub_000000014137B260(Registry_14137B260* pThis, unsigned long long nKey)
{
    LockGuard_14137B260 tGuard(pThis->pLock);
    HashTable_14137B260* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_14137B260** ppLink = &pTable->ppBuckets[HashKey_14137B260(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_14137B260* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_14137B260* pNode = *ppLink;
        if (pNode)
        {
            HashNode_14137B260* pNext = pNode->pNext;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --pTable->nSize;
        }
    }
}
