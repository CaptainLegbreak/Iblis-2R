// Drops the shared reference held at +0x28, then the weak reference held at +0x18.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140D57CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140D57CC0
{
    void* pObject;
    RefCount_140D57CC0* pRep;

    ~SharedPtr_140D57CC0()
    {
        RefCount_140D57CC0* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct WeakPtr_140D57CC0
{
    void* pObject;
    RefCount_140D57CC0* pRep;

    ~WeakPtr_140D57CC0()
    {
        RefCount_140D57CC0* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

struct Object_140D57CC0
{
    char aUnk00[0x10];
    WeakPtr_140D57CC0 tWeak;                // 0x10
    SharedPtr_140D57CC0 tShared;            // 0x20
    ~Object_140D57CC0();
};

// 0x0000000140D57CC0
Object_140D57CC0::~Object_140D57CC0()
{
}
