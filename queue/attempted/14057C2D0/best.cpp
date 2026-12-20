// Erases nKey from a hash map of shared pointers: finds the slot that links to its node, releases the shared
// pointer, frees the node, unlinks it and decrements the count. Returns 1 when the key was there, else 0.
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_14057C2D0
{
    virtual ~RefCount_14057C2D0() = 0;
    virtual void Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0C

    void Release()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_14057C2D0
{
    void* pObject;                              // 0x00
    RefCount_14057C2D0* pRefCount;              // 0x08

    ~SharedPtr_14057C2D0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};

struct Node_14057C2D0
{
    Node_14057C2D0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nPad;                          // 0x0C
    SharedPtr_14057C2D0 tValue;                 // 0x10
};

struct SharedMap_14057C2D0
{
    unsigned long long nBuckets;                // 0x00
    Node_14057C2D0** pBuckets;                  // 0x08
    unsigned long long nCount;                  // 0x10

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    unsigned long long Erase(const unsigned int& nKey);
};

// 0x000000014057C2D0
unsigned long long SharedMap_14057C2D0::Erase(const unsigned int& nKey)
{
    if (!pBuckets)
        return 0;
    Node_14057C2D0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
    for (Node_14057C2D0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    Node_14057C2D0* pNode = *ppSlot;
    if (!pNode)
        return 0;
    Node_14057C2D0* pNext = pNode->pNext;
    pNode->~Node_14057C2D0();
    sub_0000000140BB4BD0()->Free(pNode);
    *ppSlot = pNext;
    --nCount;
    return 1;
}
