// iblis: std:c++17
// A subscription's destructor: unregisters itself from its source, then destroys its callback and drops its
// reference on the shared state.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Callable_1412BC4F0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1412BC4F0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1412BC4F0()
    {
        Callable_1412BC4F0* pTarget;
        if (reinterpret_cast<Tagged14005F1C0*>(this)->bHeap)
        {
            pTarget = (Callable_1412BC4F0*)(nWord & ~1ull);
        }
        else
        {
            pTarget = (Callable_1412BC4F0*)this;
        }
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Shared_1412BC4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;
    long nRefCount;                 // 0x0C
};

struct SharedPtr_1412BC4F0
{
    Shared_1412BC4F0* pShared;
    ~SharedPtr_1412BC4F0()
    {
        Shared_1412BC4F0* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy();
        }
    }
};

struct Source_1412BC4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Unsubscribe(unsigned long long nId);
};

struct Subscription_1412BC4F0
{
    char pad00[0x10];
    Source_1412BC4F0* pSource;      // 0x10
    char pad18[0x20 - 0x18];
    SharedPtr_1412BC4F0 tShared;    // 0x20
    Function_1412BC4F0 tCallback;   // 0x28
    char pad38[0x50 - 0x38];
    unsigned long long nId;         // 0x50

    ~Subscription_1412BC4F0();
};

// 0x00000001412BC4F0
Subscription_1412BC4F0::~Subscription_1412BC4F0()
{
    pSource->Unsubscribe(nId);
}
