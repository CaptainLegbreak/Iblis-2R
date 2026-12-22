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
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

struct Object_140B1AD20
{
    char unk0x000[0x651];
    bool bShared;                           // 0x651
};
void sub_0000000140BCE970(Object_140B1AD20* pObject, bool bLast) noexcept(false);   // 0x0000000140BCE970
// iblis: differs this unit's own view of the types; same registers and sizes

// What the tree is keyed by: ordered by the number at 0x60, then by the one at 0x5C.
struct Key_140B1AEA0
{
    unsigned char pad00[0x5C];
    unsigned int n5C;                       // 0x5C
    int n60;                                // 0x60
};
struct RBTree_140820740;
unsigned long long sub_0000000140B1AEA0(RBTree_140820740* pTree, Key_140B1AEA0* const& pKey);   // 0x0000000140B1AEA0

struct Lock_140B19BC0
{
    char tLock[8];
};
struct LockGuard_140B19BC0
{
    Lock_140B19BC0* pLock;
    LockGuard_140B19BC0(Lock_140B19BC0* pLock) : pLock(pLock) { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(pLock)); }
    ~LockGuard_140B19BC0() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(pLock)); }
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

struct Owned_140B19BC0
{
    virtual ~Owned_140B19BC0();
};

struct ObjectNode_140B19BC0
{
    ObjectNode_140B19BC0* pNext;            // 0x00
    unsigned int nKey;                      // 0x08
    Object_140B1AD20* pObject;              // 0x10
};
struct OwnedNode_140B19BC0
{
    OwnedNode_140B19BC0* pNext;             // 0x00
    unsigned int nKey;                      // 0x08
    Owned_140B19BC0* pObject;               // 0x10
};

template <class Node>
struct HashMap_140B19BC0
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

__forceinline void CloseObject(ObjectNode_140B19BC0* pNode)
{
    if (pNode->pObject)
    {
        sub_0000000140BCE970(pNode->pObject, !pNode->pObject->bShared);
        pNode->pObject = nullptr;
    }
}

struct Manager_140B19BC0
{
    char pad00[0x54];
    bool bTracked;                          // 0x54
    char pad55[0x130 - 0x55];
    char tTree[0x28];                       // 0x130
    HashMap_140B19BC0<OwnedNode_140B19BC0> tOwned;     // 0x158
    Lock_140B19BC0 tOwnedLock;              // 0x170 (unused here)
    Lock_140B19BC0 tTreeLock;               // 0x178
    HashMap_140B19BC0<ObjectNode_140B19BC0> tObjects;  // 0x180
    char pad198[0x1C0 - 0x198];
    Lock_140B19BC0 tObjectLock;             // 0x1C0
};
extern Manager_140B19BC0* g_0000000141E53618;   // 0x0000000141E53618

// Forgets everything kept for pKey: closes and drops its object, takes it out of the ordered tree, and destroys
// what is owned for it.
// 0x0000000140B19BC0
void sub_0000000140B19BC0(Key_140B1AEA0* pKey)
{
    if (!pKey)
        return;
    unsigned int nKey = pKey->n5C;
    if (g_0000000141E53618->bTracked)
    {
        LockGuard_140B19BC0 tGuard(&g_0000000141E53618->tObjectLock);
        HashMap_140B19BC0<ObjectNode_140B19BC0>& tMap = g_0000000141E53618->tObjects;
        ObjectNode_140B19BC0** ppBuckets = tMap.ppBuckets;
        unsigned long long nBuckets = tMap.nBuckets;
        if (ppBuckets)
        {
            ObjectNode_140B19BC0** ppBucket = &ppBuckets[fmix64(nKey) & (nBuckets - 1)];
            ObjectNode_140B19BC0* pFound = *HashMap_140B19BC0<ObjectNode_140B19BC0>::FindLink(ppBucket, nKey);
            if (pFound)
            {
                CloseObject(pFound);
                HashMap_140B19BC0<ObjectNode_140B19BC0>& tMap2 = g_0000000141E53618->tObjects;
                for (ObjectNode_140B19BC0* p = *ppBucket; p; )
                {
                    ObjectNode_140B19BC0* pNext = p->pNext;
                    if (p == pFound)
                    {
                        CloseObject(p);
                        sub_0000000140BB4BD0()->Free(p);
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
    LockGuard_140B19BC0 tGuard(&g_0000000141E53618->tTreeLock);
    sub_0000000140B1AEA0(reinterpret_cast<RBTree_140820740*>(g_0000000141E53618->tTree), pKey);
    HashMap_140B19BC0<OwnedNode_140B19BC0>& tMap = g_0000000141E53618->tOwned;
    if (tMap.ppBuckets)
    {
        OwnedNode_140B19BC0** ppLink = HashMap_140B19BC0<OwnedNode_140B19BC0>::FindLink(tMap.Bucket(nKey), nKey);
        OwnedNode_140B19BC0* pNode = *ppLink;
        if (pNode)
        {
            OwnedNode_140B19BC0* pNext = pNode->pNext;
            if (pNode->pObject)
                delete pNode->pObject;
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --tMap.nCount;
        }
    }
}
