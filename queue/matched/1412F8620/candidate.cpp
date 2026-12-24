struct ILock_1412F8620
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_1412F8620
{
    HashNode_1412F8620* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_1412F8620
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1412F8620** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_1412F8620(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_1412F8620
{
    ILock_1412F8620* pLock;
    explicit LockGuard_1412F8620(ILock_1412F8620* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_1412F8620() { pLock->Unlock(); }
};

struct Registry_1412F8620
{
    char unk00[0x40];
    ILock_1412F8620* pLock;                 // 0x40
    char unk48[0x140 - 0x48];
    HashTable_1412F8620 tTable;             // 0x138
};

// Under the registry's lock, returns the value stored for nKey in its hash table, or null.
// 0x00000001412F8620
void* sub_00000001412F8620(Registry_1412F8620* pThis, unsigned long long nKey)
{
    LockGuard_1412F8620 tGuard(pThis->pLock);
    HashTable_1412F8620* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_1412F8620** ppLink = &pTable->ppBuckets[HashKey_1412F8620(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_1412F8620* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_1412F8620* pNode = *ppLink;
        if (pNode)
            return pNode->pValue;
    }
    return nullptr;
}
