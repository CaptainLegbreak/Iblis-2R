// Gets the owner reference through 0x140B3DB20 and registers the callback 0x140B3E000 for this object with the
// owner's dispatcher (slot 2 of the object at +0xA00 of its context), then drops the reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pTarget, long long nValue);
#pragma intrinsic(_InterlockedExchangeAdd64)

struct Dispatcher_140B3EBF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Register(void (*pCallback)(void*), void* pContext);
};

struct Context_140B3EBF0
{
    char aUnk000[0xa00];
    Dispatcher_140B3EBF0* pDispatcher;      // 0xA00
};

struct Owner_140B3EBF0
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long nRefs;                    // 0x08
    char aUnk0C[0x10 - 0x0C];
    Context_140B3EBF0* pContext;            // 0x10
};

struct OwnerRef_140B3EBF0
{
    Owner_140B3EBF0* pOwner;                // 0x00
    volatile long long* pCounter;           // 0x08

    ~OwnerRef_140B3EBF0()
    {
        if (pCounter)
            _InterlockedExchangeAdd64(pCounter, 1);
        if (_InterlockedExchangeAdd(&pOwner->nRefs, -1) == 1)
            pOwner->DeleteThis();
    }
};

void sub_0000000140B3E000(void* pContext);   // 0x0000000140B3E000

struct Object_140B3EBF0
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) OwnerRef_140B3EBF0 GetOwner();   // 0x0000000140B3DB20
    void Attach();
};

// 0x0000000140B3EBF0
void Object_140B3EBF0::Attach()
{
    OwnerRef_140B3EBF0 tOwner = GetOwner();
    tOwner.pOwner->pContext->pDispatcher->Register(sub_0000000140B3E000, this);
}
