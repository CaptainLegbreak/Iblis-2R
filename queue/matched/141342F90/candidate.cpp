// iblis: std:c++17
// A subscription's destructor: unregisters itself from its source, then destroys its callback and drops its
// reference on the shared state.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Callable_141342F90
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141342F90
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_141342F90()
    {
        Callable_141342F90* pTarget;
        if (reinterpret_cast<Tagged14005F1C0*>(this)->bHeap)
        {
            pTarget = (Callable_141342F90*)(nWord & ~1ull);
        }
        else
        {
            pTarget = (Callable_141342F90*)this;
        }
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Shared_141342F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;
    long nRefCount;                 // 0x0C
};

struct SharedPtr_141342F90
{
    Shared_141342F90* pShared;
    ~SharedPtr_141342F90()
    {
        Shared_141342F90* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy();
        }
    }
};

struct Source_141342F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Unsubscribe(unsigned long long nId);
};

struct Subscription_141342F90
{
    char pad00[0x10];
    Source_141342F90* pSource;      // 0x10
    char pad18[0x20 - 0x18];
    SharedPtr_141342F90 tShared;    // 0x20
    Function_141342F90 tCallback;   // 0x28
    char pad38[0x50 - 0x38];
    unsigned long long nId;         // 0x50

    ~Subscription_141342F90();
};

// 0x0000000141342F90
Subscription_141342F90::~Subscription_141342F90()
{
    pSource->Unsubscribe(nId);
}
