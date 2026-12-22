extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCountBase_14138BD70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct SharedPtr_14138BD70
{
    void* pObject;                      // 0x00
    RefCountBase_14138BD70* pRep;       // 0x08

    ~SharedPtr_14138BD70()
    {
        RefCountBase_14138BD70* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            RefCountBase_14138BD70* const& pOldRef = pOld;
            long nWeaks = _InterlockedExchangeAdd(&pOldRef->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOldRef->DeleteThis();
        }
    }
};

struct Node_14138BD70
{
    Node_14138BD70* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    SharedPtr_14138BD70 tValue;         // 0x10
};

static __forceinline unsigned long long HashKey_14138BD70(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashMap_14138BD70
{
    unsigned long long nBuckets;        // 0x00
    Node_14138BD70** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // Removes the entry with this key; returns how many were removed (0 or 1).  Inlined from 0x14138BD70.
    __forceinline unsigned long long Erase(const unsigned long long& nKey)
    {
        if (!ppBuckets)
            return 0;
        Node_14138BD70** ppLink = &ppBuckets[HashKey_14138BD70(nKey) & (nBuckets - 1)];
        for (Node_14138BD70* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        Node_14138BD70* pNode = *ppLink;
        if (!pNode)
            return 0;
        Node_14138BD70* pNext = pNode->pNext;
        pNode->~Node_14138BD70();
        sub_0000000140BB4BD0()->Free(pNode);
        *ppLink = pNext;
        --nCount;
        return 1;
    }
};

struct ILock_14138BC30
{
    virtual void Slot0();
    virtual void Lock(int nReason);
    virtual void Unlock();
};

struct Guard_14138BC30
{
    ILock_14138BC30* pLock;

    Guard_14138BC30(ILock_14138BC30* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14138BC30() { pLock->Unlock(); }
};

struct Owner_14138BC30
{
    char unknown0x00[0x20];
    ILock_14138BC30* pLock;             // 0x20
    char unknown0x28[0x320 - 0x28];
    HashMap_14138BD70 tEntries;         // 0x320

    void sub_000000014138BC30(unsigned long long nKey);
};

// Removes the entry with this key from the owner's map, under its lock.
// 0x000000014138BC30
void Owner_14138BC30::sub_000000014138BC30(unsigned long long nKey)
{
    Guard_14138BC30 tGuard(pLock);
    tEntries.Erase(nKey);
}
