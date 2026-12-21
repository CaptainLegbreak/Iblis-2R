// A lock with Lock (slot 1, takes a flag) and Unlock (slot 2).
struct ILock_1413872A0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Node_1413872A0
{
    Node_1413872A0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct Registry_1413872A0
{
    char pad000[0x40];
    ILock_1413872A0* pLock;                 // 0x040
    char pad048[0xF0];
    unsigned long long nBuckets;            // 0x138
    Node_1413872A0** ppBuckets;             // 0x140
};

// A scoped lock: locks on construction, unlocks on destruction.
struct Guard_1413872A0
{
    ILock_1413872A0* pLock;

    Guard_1413872A0(ILock_1413872A0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1413872A0() { pLock->Unlock(); }
};

static inline void* Find_1413872A0(const Registry_1413872A0* pThis, unsigned long long nKey)
{
    Node_1413872A0** ppBuckets = pThis->ppBuckets;
    if (!ppBuckets)
        return 0;
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_1413872A0** ppLink = &ppBuckets[nHash & (pThis->nBuckets - 1)];
    for (Node_1413872A0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_1413872A0* pNode = *ppLink;
    if (!pNode)
        return 0;
    return pNode->pValue;
}

// Looks the key up under the lock; returns its value or null.
// 0x00000001413872A0
void* sub_00000001413872A0(Registry_1413872A0* pThis, unsigned long long nKey)
{
    Guard_1413872A0 tGuard(pThis->pLock);
    return Find_1413872A0(pThis, nKey);
}
