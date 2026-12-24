// iblis: eh:sc
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

struct Object_140AA0E50
{
    char unk0x000[0x651];
    bool bShared;                           // 0x651
};
void sub_0000000140B53D80(Object_140AA0E50* pObject, bool bLast) noexcept(false);   // 0x0000000140B53D80
// iblis: differs this unit's own view of the types; same registers and sizes

// What the tree is keyed by: ordered by the number at 0x60, then by the one at 0x5C.
struct Key_140AA0FD0
{
    unsigned char pad00[0x5C];
    unsigned int n5C;                       // 0x5C
    int n60;                                // 0x60
};
struct RBTree_1407AF620;
unsigned long long sub_0000000140AA0FD0(RBTree_1407AF620* pTree, Key_140AA0FD0* const& pKey);   // 0x0000000140AA0FD0

struct Lock_140A9FD20
{
    char tLock[8];
};
struct LockGuard_140A9FD20
{
    Lock_140A9FD20* pLock;
    LockGuard_140A9FD20(Lock_140A9FD20* pLock) : pLock(pLock) { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(pLock)); }
    ~LockGuard_140A9FD20() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(pLock)); }
};

inline unsigned long long fmix64(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}

struct Owned_140A9FD20
{
    virtual ~Owned_140A9FD20();
};

struct ObjectNode_140A9FD20
{
    ObjectNode_140A9FD20* pNext;            // 0x00
    unsigned int nKey;                      // 0x08
    Object_140AA0E50* pObject;              // 0x10
};
struct OwnedNode_140A9FD20
{
    OwnedNode_140A9FD20* pNext;             // 0x00
    unsigned int nKey;                      // 0x08
    Owned_140A9FD20* pObject;               // 0x10
};

template <class Node>
struct HashMap_140A9FD20
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10

    Node** Bucket(unsigned int nKey) { return &ppBuckets[fmix64(nKey) & (nBuckets - 1)]; }
    static Node** FindLink(Node** ppLink, unsigned int nKey)
    {
        for (Node* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        return ppLink;
    }
};

__forceinline void CloseObject(ObjectNode_140A9FD20* pNode)
{
    if (pNode->pObject)
    {
        sub_0000000140B53D80(pNode->pObject, !pNode->pObject->bShared);
        pNode->pObject = nullptr;
    }
}

struct Manager_140A9FD20
{
    char pad00[0x54];
    bool bTracked;                          // 0x54
    char pad55[0x130 - 0x55];
    char tTree[0x28];                       // 0x130
    HashMap_140A9FD20<OwnedNode_140A9FD20> tOwned;     // 0x158
    Lock_140A9FD20 tOwnedLock;              // 0x170 (unused here)
    Lock_140A9FD20 tTreeLock;               // 0x178
    HashMap_140A9FD20<ObjectNode_140A9FD20> tObjects;  // 0x180
    char pad198[0x1C0 - 0x198];
    Lock_140A9FD20 tObjectLock;             // 0x1C0
};
extern Manager_140A9FD20* g_0000000141D64398;   // 0x0000000141D64398

// Forgets everything kept for pKey: closes and drops its object, takes it out of the ordered tree, and destroys
// what is owned for it.
// 0x0000000140A9FD20
void sub_0000000140A9FD20(Key_140AA0FD0* pKey)
{
    if (!pKey)
        return;
    unsigned int nKey = pKey->n5C;
    if (g_0000000141D64398->bTracked)
    {
        LockGuard_140A9FD20 tGuard(&g_0000000141D64398->tObjectLock);
        HashMap_140A9FD20<ObjectNode_140A9FD20>& tMap = g_0000000141D64398->tObjects;
        ObjectNode_140A9FD20** ppBuckets = tMap.ppBuckets;
        unsigned long long nBuckets = tMap.nBuckets;
        if (ppBuckets)
        {
            ObjectNode_140A9FD20** ppBucket = &ppBuckets[fmix64(nKey) & (nBuckets - 1)];
            ObjectNode_140A9FD20* pFound = *HashMap_140A9FD20<ObjectNode_140A9FD20>::FindLink(ppBucket, nKey);
            if (pFound)
            {
                CloseObject(pFound);
                HashMap_140A9FD20<ObjectNode_140A9FD20>& tMap2 = g_0000000141D64398->tObjects;
                for (ObjectNode_140A9FD20* p = *ppBucket; p; )
                {
                    ObjectNode_140A9FD20* pNext = p->pNext;
                    if (p == pFound)
                    {
                        CloseObject(p);
                        sub_0000000140B3AC60()->Free(p);
                        *ppBucket = pNext;
                        --tMap2.nCount;
                        break;
                    }
                    ppBucket = &p->pNext;
                    p = pNext;
                }
            }
        }
    }
    LockGuard_140A9FD20 tGuard(&g_0000000141D64398->tTreeLock);
    sub_0000000140AA0FD0(reinterpret_cast<RBTree_1407AF620*>(g_0000000141D64398->tTree), pKey);
    HashMap_140A9FD20<OwnedNode_140A9FD20>& tMap = g_0000000141D64398->tOwned;
    if (tMap.ppBuckets)
    {
        OwnedNode_140A9FD20** ppLink = HashMap_140A9FD20<OwnedNode_140A9FD20>::FindLink(tMap.Bucket(nKey), nKey);
        OwnedNode_140A9FD20* pNode = *ppLink;
        if (pNode)
        {
            OwnedNode_140A9FD20* pNext = pNode->pNext;
            if (pNode->pObject)
                delete pNode->pObject;
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --tMap.nCount;
        }
    }
}
