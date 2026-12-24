#include <intrin.h>

// A shared object's control block: strong count at +8, weak count at +0xC.
struct Control_141465180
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
            long n = _InterlockedExchangeAdd(&nWeaks, -1);
            if (n - 1 == 0)
                DeleteThis();
        }
    }
};

struct Owner_141479E70;
bool sub_0000000141479E70(Owner_141479E70* pObject);   // 0x0000000141479E70

typedef Owner_141479E70 Listener_141465180;

// A shared pointer made from a weak one: empty when the object is gone.
struct Shared_141465180
{
    Listener_141465180* p;
    Control_141465180* pControl;

    Shared_141465180(Listener_141465180* pObject, Control_141465180* pCtl) : p(pObject), pControl(pCtl)
    {
        if (pControl && !pControl->Lock())
            p = nullptr;
    }
    Shared_141465180() : p(nullptr), pControl(nullptr) {}
    Shared_141465180(const Shared_141465180& t) : p(t.p), pControl(t.pControl)
    {
        if (pControl && !pControl->Lock())
            p = nullptr;
    }
    ~Shared_141465180()
    {
        if (pControl)
            pControl->Release();
    }
};

struct Node_141465180
{
    Node_141465180* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Listener_141465180* pListener;          // 0x10  weak
    Control_141465180* pControl;            // 0x18
};

struct Iterator_141465180
{
    Node_141465180* pNode;
    Node_141465180** ppBucket;
    Node_141465180** ppEnd;

    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141465180& operator++()
    {
        if (pNode > (Node_141465180*)0) pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
};

struct Owner_141465180
{
    char pad00[0x640];
    unsigned long long nBucketCount;        // 0x640
    Node_141465180** ppBuckets;             // 0x648

    Iterator_141465180 begin()
    {
        Iterator_141465180 tIt;
        tIt.ppEnd = ppBuckets + nBucketCount;
        tIt.ppBucket = ppBuckets;
        tIt.pNode = *ppBuckets;
        if (tIt.pNode <= (Node_141465180*)0)
            tIt.NextBucket();
        return tIt;
    }

    Shared_141465180 sub_0000000141465180();
};

// The first object in the map that is still alive and for which 0x141479E70 holds, or none.
// 0x0000000141465180
Shared_141465180 Owner_141465180::sub_0000000141465180()
{
    if (ppBuckets)
    {
        for (Iterator_141465180 tIt = begin(); tIt.pNode; ++tIt)
        {
            Shared_141465180 tListener(tIt.pNode->pListener, tIt.pNode->pControl);
            if (sub_0000000141479E70(tListener.p))
                return tListener;
        }
    }
    return Shared_141465180();
}
