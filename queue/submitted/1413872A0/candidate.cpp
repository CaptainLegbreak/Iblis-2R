struct ILock_1413872A0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};

struct HashNode_1413872A0
{
    HashNode_1413872A0* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

// A blz chained hash table keyed by a 64-bit value.
struct HashTable_1413872A0
{
    unsigned long long nBucketCount;        // 0x00
    HashNode_1413872A0** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
};

static __forceinline unsigned long long HashKey_1413872A0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct LockGuard_1413872A0
{
    ILock_1413872A0* pLock;
    explicit LockGuard_1413872A0(ILock_1413872A0* pTarget) : pLock(pTarget) { pLock->Lock(false); }
    ~LockGuard_1413872A0() { pLock->Unlock(); }
};

struct Registry_1413872A0
{
    char unk00[0x40];
    ILock_1413872A0* pLock;                 // 0x40
    char unk48[0x138 - 0x48];
    HashTable_1413872A0 tTable;             // 0x138
};

// Under the registry's lock, returns the value stored for nKey in its hash table, or null.
// 0x00000001413872A0
void* sub_00000001413872A0(Registry_1413872A0* pThis, unsigned long long nKey)
{
    LockGuard_1413872A0 tGuard(pThis->pLock);
    HashTable_1413872A0* pTable = &pThis->tTable;
    if (pTable->ppBuckets)
    {
        HashNode_1413872A0** ppLink = &pTable->ppBuckets[HashKey_1413872A0(nKey) & (pTable->nBucketCount - 1)];
        for (HashNode_1413872A0* pIter = *ppLink; pIter; pIter = pIter->pNext)
        {
            if (nKey == pIter->nKey)
                break;
            ppLink = &pIter->pNext;
        }
        HashNode_1413872A0* pNode = *ppLink;
        if (pNode)
            return pNode->pValue;
    }
    return nullptr;
}
