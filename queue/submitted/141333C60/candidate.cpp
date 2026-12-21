struct ILock_141333C60
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_141333C60
{
    HashNode_141333C60* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_141333C60
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_141333C60** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_141333C60(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_141333C60
{
    ILock_141333C60* pLock;
    explicit LockGuard_141333C60(ILock_141333C60* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_141333C60() { pLock->Unlock(); }
};

struct Registry_141333C60
{
    char unk00[0x10];
    ILock_141333C60* pLock;                 // 0x10
    char unk18[0x80 - 0x18];
    HashTable_141333C60 tTable;             // 0x80
};

// Under the registry's lock, returns the value stored for nKey in its hash table, or null.
// 0x0000000141333C60
void* sub_0000000141333C60(Registry_141333C60* pThis, unsigned long long nKey)
{
    LockGuard_141333C60 tGuard(pThis->pLock);
    HashTable_141333C60* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_141333C60** ppLink = &pTable->ppBuckets[HashKey_141333C60(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_141333C60* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_141333C60* pNode = *ppLink;
        if (pNode)
            return pNode->pValue;
    }
    return nullptr;
}
