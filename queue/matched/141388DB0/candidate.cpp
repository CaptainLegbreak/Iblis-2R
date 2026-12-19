extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)


struct RefCount_141388DB0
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

struct SharedPtr_141388DB0
{
    void* pObject;
    RefCount_141388DB0* pRep;

    ~SharedPtr_141388DB0()
    {
        if (pRep)
            pRep->DecRef();
    }
};

extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

// The base: its destructor leaves the base vtable.
struct Base_141388DB0
{
    const void* pVtbl;                      // 0x00

    ~Base_141388DB0()
    {
        pVtbl = g_000000014173CBA8;
    }
};

struct Object_141388DB0 : Base_141388DB0
{
    char pad08[0x20];
    SharedPtr_141388DB0 tFirst;             // 0x28
    SharedPtr_141388DB0 tSecond;            // 0x38
    SharedPtr_141388DB0 tThird;             // 0x48

    ~Object_141388DB0();
};

// The destructor: drops the three shared references, last first; the base follows.
// 0x0000000141388DB0
Object_141388DB0::~Object_141388DB0()
{
}
