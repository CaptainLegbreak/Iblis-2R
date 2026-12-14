// Destructor: drops the weak reference held at +0x40, then the shared reference held at +0x18.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_140856B60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140856B60
{
    void* pObject;
    RefCount_140856B60* pRep;

    ~SharedPtr_140856B60()
    {
        RefCount_140856B60* pLocal = pRep;
        if (pLocal && _InterlockedExchangeAdd(&pLocal->nUses, -1) == 1)
        {
            pLocal->Destroy();
            if (_InterlockedDecrement(&pLocal->nWeaks) == 0)
                pLocal->DeleteThis();
        }
    }
};

struct WeakPtr_140856B60
{
    void* pObject;
    RefCount_140856B60* pRep;

    ~WeakPtr_140856B60()
    {
        RefCount_140856B60* pLocal = pRep;
        if (pLocal && _InterlockedExchangeAdd(&pLocal->nWeaks, -1) == 1)
            pLocal->DeleteThis();
    }
};

extern const char g_0000000141759AA0[];   // 0x0000000141759AA0

struct Object_140856B60
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x10 - 0x08];
    SharedPtr_140856B60 tShared;            // 0x10
    char aUnk20[0x38 - 0x20];
    WeakPtr_140856B60 tWeak;                // 0x38
    ~Object_140856B60();
};

// 0x0000000140856B60
Object_140856B60::~Object_140856B60()
{
    pVtbl = g_0000000141759AA0;
}
