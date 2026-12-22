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

struct RefCountBase_14057C2D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct SharedPtr_14057C2D0
{
    void* pObject;
    RefCountBase_14057C2D0* pRep;

    ~SharedPtr_14057C2D0()
    {
        RefCountBase_14057C2D0* pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Node_14057C2D0
{
    Node_14057C2D0* pNext;              // 0x00
    unsigned int nKey;                  // 0x08
    SharedPtr_14057C2D0 tValue;         // 0x10
};

static __forceinline unsigned long long HashKey_14057C2D0(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashMap_14057C2D0
{
    unsigned long long nBuckets;        // 0x00
    Node_14057C2D0** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    unsigned long long Erase(const unsigned int& nKey);
};

// Removes the entry with this key; returns how many were removed (0 or 1).
// 0x000000014057C2D0
unsigned long long HashMap_14057C2D0::Erase(const unsigned int& nKey)
{
    if (!ppBuckets)
        return 0;
    Node_14057C2D0** ppLink = &ppBuckets[HashKey_14057C2D0(nKey) & (nBuckets - 1)];
    for (Node_14057C2D0* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    Node_14057C2D0* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_14057C2D0* pNext = pNode->pNext;
    pNode->~Node_14057C2D0();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppLink = pNext;
    --nCount;
    return 1;
}
