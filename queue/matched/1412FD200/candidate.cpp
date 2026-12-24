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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCountBase_1412FD340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct SharedPtr_1412FD340
{
    void* pObject;                      // 0x00
    RefCountBase_1412FD340* pRep;       // 0x08

    ~SharedPtr_1412FD340()
    {
        RefCountBase_1412FD340* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            RefCountBase_1412FD340* const& pOldRef = pOld;
            long nWeaks = _InterlockedExchangeAdd(&pOldRef->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOldRef->DeleteThis();
        }
    }
};

struct Node_1412FD340
{
    Node_1412FD340* pNext;              // 0x00
    unsigned long long nKey;            // 0x08
    SharedPtr_1412FD340 tValue;         // 0x10
};

static __forceinline unsigned long long HashKey_1412FD340(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashMap_1412FD340
{
    unsigned long long nBuckets;        // 0x00
    Node_1412FD340** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    // Removes the entry with this key; returns how many were removed (0 or 1).  Inlined from 0x1412FD340.
    __forceinline unsigned long long Erase(const unsigned long long& nKey)
    {
        if (!ppBuckets)
            return 0;
        Node_1412FD340** ppLink = &ppBuckets[HashKey_1412FD340(nKey) & (nBuckets - 1)];
        for (Node_1412FD340* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        Node_1412FD340* pNode = *ppLink;
        if (!pNode)
            return 0;
        Node_1412FD340* pNext = pNode->pNext;
        pNode->~Node_1412FD340();
        sub_0000000140B3AC60()->Free(pNode);
        *ppLink = pNext;
        --nCount;
        return 1;
    }
};

struct ILock_1412FD200
{
    virtual void Slot0();
    virtual void Lock(int nReason);
    virtual void Unlock();
};

struct Guard_1412FD200
{
    ILock_1412FD200* pLock;

    Guard_1412FD200(ILock_1412FD200* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412FD200() { pLock->Unlock(); }
};

struct Owner_1412FD200
{
    char unknown0x00[0x20];
    ILock_1412FD200* pLock;             // 0x20
    char unknown0x28[0x328 - 0x28];
    HashMap_1412FD340 tEntries;         // 0x320

    void sub_00000001412FD200(unsigned long long nKey);
};

// Removes the entry with this key from the owner's map, under its lock.
// 0x00000001412FD200
void Owner_1412FD200::sub_00000001412FD200(unsigned long long nKey)
{
    Guard_1412FD200 tGuard(pLock);
    tEntries.Erase(nKey);
}
