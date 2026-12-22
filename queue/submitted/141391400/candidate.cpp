#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCountBase_141391400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct SharedPtr_141391400
{
    void* pObject;
    RefCountBase_141391400* pRep;

    ~SharedPtr_141391400()
    {
        RefCountBase_141391400* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Node_141391400
{
    Node_141391400* pNext;              // 0x00
    unsigned short nKey;                // 0x08
    SharedPtr_141391400 tValue;         // 0x10
};

static __forceinline unsigned long long HashKey_141391400(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashMap_141391400
{
    unsigned long long nBuckets;        // 0x00
    Node_141391400** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    __forceinline void Erase(unsigned short nKey);
};

__forceinline void HashMap_141391400::Erase(unsigned short nKey)
{
    if (!ppBuckets)
        return;
    Node_141391400** ppLink = &ppBuckets[HashKey_141391400(nKey) & (nBuckets - 1)];
    for (Node_141391400* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    Node_141391400* pNode = *ppLink;
    if (!pNode)
        return;
    Node_141391400* pNext = pNode->pNext;
    pNode->~Node_141391400();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --nCount;
}

struct Owner_141391400
{
    char unk0x00[0x28];
    HashMap_141391400 tMap;             // 0x28

    void Remove(unsigned short nKey);
};

// Removes the entry for this 16-bit key from the owner's map, dropping its shared value.
// 0x0000000141391400
void Owner_141391400::Remove(unsigned short nKey)
{
    tMap.Erase(nKey);
}
