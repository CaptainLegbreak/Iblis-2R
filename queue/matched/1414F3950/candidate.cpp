#include <intrin.h>

// A shared object's control block: strong count at +8, weak count at +0xC.
struct Control_1414F3950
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

struct sub_00000001415084B0_Object;
bool sub_00000001415084B0(sub_00000001415084B0_Object* pObject);   // 0x00000001415084B0

typedef sub_00000001415084B0_Object Listener_1414F3950;

// A shared pointer made from a weak one: empty when the object is gone.
struct Shared_1414F3950
{
    Listener_1414F3950* p;
    Control_1414F3950* pControl;

    Shared_1414F3950(Listener_1414F3950* pObject, Control_1414F3950* pCtl) : p(pObject), pControl(pCtl)
    {
        if (pControl && !pControl->Lock())
            p = nullptr;
    }
    ~Shared_1414F3950()
    {
        if (pControl)
            pControl->Release();
    }
};

struct Node_1414F3950
{
    Node_1414F3950* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Listener_1414F3950* pListener;          // 0x10  weak
    Control_1414F3950* pControl;            // 0x18
};

struct Iterator_1414F3950
{
    Node_1414F3950* pNode;
    Node_1414F3950** ppBucket;
    Node_1414F3950** ppEnd;

    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1414F3950& operator++()
    {
        if (pNode > (Node_1414F3950*)0) pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
};

struct Owner_1414F3950
{
    char pad00[0x640];
    unsigned long long nBucketCount;        // 0x640
    Node_1414F3950** ppBuckets;             // 0x648

    Iterator_1414F3950 begin()
    {
        Iterator_1414F3950 tIt;
        tIt.ppEnd = ppBuckets + nBucketCount;
        tIt.ppBucket = ppBuckets;
        tIt.pNode = *ppBuckets;
        if (tIt.pNode <= (Node_1414F3950*)0)
            tIt.NextBucket();
        return tIt;
    }

    bool sub_00000001414F3950();
};

// Whether 0x1415084B0 fails for any object in the map that is still alive.
// 0x00000001414F3950
bool Owner_1414F3950::sub_00000001414F3950()
{
    if (!ppBuckets)
        return false;
    for (Iterator_1414F3950 tIt = begin(); tIt.pNode; ++tIt)
    {
        Shared_1414F3950 tListener(tIt.pNode->pListener, tIt.pNode->pControl);
        if (!sub_00000001415084B0(tListener.p))
            return true;
    }
    return false;
}
