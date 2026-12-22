#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// The game's shared pointer control block: atomic use and weak counts, then destroy and delete.
struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};

__forceinline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0* pRep)
{
    long nCount = pRep->nUses.load(std::memory_order_relaxed);
    while (nCount != 0)
    {
        if (pRep->nUses.compare_exchange_weak(nCount, nCount + 1))
            return true;
    }
    return false;
}

__forceinline void Release_14027D6D0(RefCount_14027D6D0* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

template <class T>
struct SharedPtr
{
    T* pObject;                             // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    SharedPtr() : pObject(nullptr), pRep(nullptr) {}
    __forceinline SharedPtr(const SharedPtr& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !IncrementIfNonZero_14027D6D0(pRep))
            pObject = nullptr;
    }
    __forceinline ~SharedPtr()
    {
        if (pRep)
            Release_14027D6D0(pRep);
    }
    __forceinline void Reset()
    {
        RefCount_14027D6D0* pOld = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pOld)
            Release_14027D6D0(pOld);
    }
};

struct Member_14055E330
{
    char ab00[0x48];                        // 0x00
    unsigned long long nGroupId;            // 0x48
};

struct Id
{
    unsigned int n;                         // 0x00
    __forceinline ~Id() {}
    Id& operator=(Id&& o) { n = o.n; return *this; }
};

struct IdArray_14055E330
{
    Id* pData;                              // 0x00
    unsigned long long nSize;               // 0x08
};

struct Group_14055E330
{
    char ab00[0xD0];                        // 0x00
    IdArray_14055E330 tMembers;             // 0xD0
};

template <class K, class V>
struct Node_14055E330
{
    Node_14055E330* pNext;                  // 0x00
    K tKey;                                 // 0x08
    V tValue;                               // 0x10
};

struct GroupEntry_14055E330
{
    void* p00;                              // 0x00
    SharedPtr<Group_14055E330> tGroup;      // 0x08
};

__forceinline unsigned long long HashKey(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}

template <class K, class V>
struct Table_14055E330
{
    typedef Node_14055E330<K, V> Node;
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    unsigned long long unk18;               // 0x18

    __forceinline Node** FindLink(K tKey)
    {
        Node** ppLink = &ppBuckets[(nBuckets - 1) & HashKey(tKey)];
        for (Node* pNode = *ppLink; pNode && tKey != pNode->tKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Node* Find(K tKey)
    {
        return ppBuckets ? *FindLink(tKey) : nullptr;
    }
};

struct Registry_14055E330
{
    char ab000[0xF38];                                                      // 0x000
    Table_14055E330<unsigned long long, GroupEntry_14055E330> tGroups;      // 0xF38
    Table_14055E330<unsigned int, SharedPtr<Member_14055E330> > tMembers;   // 0xF58

    void RemoveMember(unsigned int nId);
};

// Takes a member out of its group's id list (the last id takes its place), then drops the registry's reference to it.
// 0x000000014055E330
void Registry_14055E330::RemoveMember(unsigned int nId)
{
    auto* pNode = tMembers.Find(nId);
    if (!pNode)
        return;
    {
        SharedPtr<Member_14055E330> tMember(pNode->tValue);
        auto* pGroupNode = tGroups.Find(tMember.pObject->nGroupId);
        if (pGroupNode)
        {
            SharedPtr<Group_14055E330> tGroup(pGroupNode->tValue.tGroup);
            IdArray_14055E330& tIds = tGroup.pObject->tMembers;
            Id* pEnd = tIds.pData + tIds.nSize;
            for (Id* p = tIds.pData; p != (tIds.pData + tIds.nSize); ++p)
            {
                if (p->n == nId)
                {
                    Id* pLast = pEnd - 1;
                    if (p != pLast)
                        *p = static_cast<Id&&>(*pLast);
                    unsigned long long n = tIds.nSize - 1;
                    for (Id* q = tIds.pData + n; q != tIds.pData + tIds.nSize; ++q)
                        q->~Id();
                    tIds.nSize = n;
                    break;
                }
            }
        }
    }
    pNode->tValue.Reset();
}
