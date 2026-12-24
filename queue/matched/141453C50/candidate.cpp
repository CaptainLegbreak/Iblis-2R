#include <intrin.h>

// A shared object's control block: strong count at +8, weak count at +0xC.
struct Control_141453C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    bool Lock()
    {
        long n = __iso_volatile_load32((const volatile int*)&nUses);
        while (n)
        {
            long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

struct Listener_141453C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool IsDone();                  // 0x18
};

// A shared pointer made from a weak one: empty when the object is gone.
struct Shared_141453C50
{
    Listener_141453C50* p;
    Control_141453C50* pControl;

    Shared_141453C50(Listener_141453C50* pObject, Control_141453C50* pCtl) : p(pObject), pControl(pCtl)
    {
        if (pControl && !pControl->Lock())
            p = nullptr;
    }
    ~Shared_141453C50()
    {
        if (pControl)
            pControl->Release();
    }
    Listener_141453C50* operator->() const { return p; }
};

struct Node_141453C50
{
    Node_141453C50* pNext;                  // 0x00
    Listener_141453C50* pListener;          // 0x08  weak
    Control_141453C50* pControl;            // 0x10
    void* pOwner;                           // 0x18
};

struct Iterator_141453C50
{
    Node_141453C50* pNode;
    Node_141453C50** ppBucket;
    Node_141453C50** ppEnd;

    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141453C50& operator++()
    {
        if (pNode > (Node_141453C50*)0) pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
};

struct Owner_141453C50
{
    char pad00[0x90];
    unsigned long long nBucketCount;        // 0x90
    Node_141453C50** ppBuckets;             // 0x98

    Iterator_141453C50 begin()
    {
        Iterator_141453C50 tIt;
        tIt.ppEnd = ppBuckets + nBucketCount;
        tIt.ppBucket = ppBuckets;
        tIt.pNode = *ppBuckets;
        if (tIt.pNode <= (Node_141453C50*)0)
            tIt.NextBucket();
        return tIt;
    }

    void sub_0000000141453C50(void* pOwner);
};

// Gives every listener that is still alive and not done the new owner.
// 0x0000000141453C50
void Owner_141453C50::sub_0000000141453C50(void* pOwner)
{
    if (!ppBuckets)
        return;
    for (Iterator_141453C50 tIt = begin(); tIt.pNode; ++tIt)
    {
        Shared_141453C50 tListener(tIt.pNode->pListener, tIt.pNode->pControl);
        if (!tListener->IsDone())
            tIt.pNode->pOwner = pOwner;
    }
}
