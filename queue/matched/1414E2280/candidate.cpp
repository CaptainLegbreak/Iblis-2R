#include <intrin.h>

// A shared object's control block: strong count at +8, weak count at +0xC.
struct Control_1414E2280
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

struct Listener_1414E2280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool IsDone();                  // 0x18
};

// A shared pointer made from a weak one: empty when the object is gone.
struct Shared_1414E2280
{
    Listener_1414E2280* p;
    Control_1414E2280* pControl;

    Shared_1414E2280(Listener_1414E2280* pObject, Control_1414E2280* pCtl) : p(pObject), pControl(pCtl)
    {
        if (pControl && !pControl->Lock())
            p = nullptr;
    }
    ~Shared_1414E2280()
    {
        if (pControl)
            pControl->Release();
    }
    Listener_1414E2280* operator->() const { return p; }
};

struct Node_1414E2280
{
    Node_1414E2280* pNext;                  // 0x00
    Listener_1414E2280* pListener;          // 0x08  weak
    Control_1414E2280* pControl;            // 0x10
    void* pOwner;                           // 0x18
};

struct Iterator_1414E2280
{
    Node_1414E2280* pNode;
    Node_1414E2280** ppBucket;
    Node_1414E2280** ppEnd;

    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1414E2280& operator++()
    {
        if (pNode > (Node_1414E2280*)0) pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
};

struct Owner_1414E2280
{
    char pad00[0x90];
    unsigned long long nBucketCount;        // 0x90
    Node_1414E2280** ppBuckets;             // 0x98

    Iterator_1414E2280 begin()
    {
        Iterator_1414E2280 tIt;
        tIt.ppEnd = ppBuckets + nBucketCount;
        tIt.ppBucket = ppBuckets;
        tIt.pNode = *ppBuckets;
        if (tIt.pNode <= (Node_1414E2280*)0)
            tIt.NextBucket();
        return tIt;
    }

    void sub_00000001414E2280(void* pOwner);
};

// Gives every listener that is still alive and not done the new owner.
// 0x00000001414E2280
void Owner_1414E2280::sub_00000001414E2280(void* pOwner)
{
    if (!ppBuckets)
        return;
    for (Iterator_1414E2280 tIt = begin(); tIt.pNode; ++tIt)
    {
        Shared_1414E2280 tListener(tIt.pNode->pListener, tIt.pNode->pControl);
        if (!tListener->IsDone())
            tIt.pNode->pOwner = pOwner;
    }
}
