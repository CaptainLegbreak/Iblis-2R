#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCountBase_141302500
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct SharedPtr_141302500
{
    void* pObject;
    RefCountBase_141302500* pRep;

    ~SharedPtr_141302500()
    {
        RefCountBase_141302500* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Node_141302500
{
    Node_141302500* pNext;              // 0x00
    unsigned short nKey;                // 0x08
    SharedPtr_141302500 tValue;         // 0x10
};

static __forceinline unsigned long long HashKey_141302500(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashMap_141302500
{
    unsigned long long nBuckets;        // 0x00
    Node_141302500** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    __forceinline void Erase(unsigned short nKey);
};

__forceinline void HashMap_141302500::Erase(unsigned short nKey)
{
    if (!ppBuckets)
        return;
    Node_141302500** ppLink = &ppBuckets[HashKey_141302500(nKey) & (nBuckets - 1)];
    for (Node_141302500* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    Node_141302500* pNode = *ppLink;
    if (!pNode)
        return;
    Node_141302500* pNext = pNode->pNext;
    pNode->~Node_141302500();
    sub_0000000140B3AC60()->Free(pNode);
    *ppLink = pNext;
    --nCount;
}

struct Owner_141302500
{
    char unk0x00[0x28];
    HashMap_141302500 tMap;             // 0x28

    void Remove(unsigned short nKey);
};

// Removes the entry for this 16-bit key from the owner's map, dropping its shared value.
// 0x0000000141302500
void Owner_141302500::Remove(unsigned short nKey)
{
    tMap.Erase(nKey);
}
