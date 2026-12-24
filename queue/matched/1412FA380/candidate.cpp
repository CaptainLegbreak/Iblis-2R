extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)


struct RefCount_1412FA380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void DecWeak()
    {
        long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecWeak();
        }
    }
};

struct SharedPtr_1412FA380
{
    void* pObject;
    RefCount_1412FA380* pRep;

    ~SharedPtr_1412FA380()
    {
        if (pRep)
            pRep->DecRef();
    }
};

extern const char g_000000014164FF38[];   // 0x000000014164FF38

// The base: its destructor leaves the base vtable.
struct Base_1412FA380
{
    const void* pVtbl;                      // 0x00

    ~Base_1412FA380()
    {
        pVtbl = g_000000014164FF38;
    }
};

struct Object_1412FA380 : Base_1412FA380
{
    char pad08[0x20];
    SharedPtr_1412FA380 tFirst;             // 0x28
    SharedPtr_1412FA380 tSecond;            // 0x38
    SharedPtr_1412FA380 tThird;             // 0x48

    ~Object_1412FA380();
};

// The destructor: drops the three shared references, last first; the base follows.
// 0x00000001412FA380
Object_1412FA380::~Object_1412FA380()
{
}
