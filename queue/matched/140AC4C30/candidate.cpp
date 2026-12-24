// Gets the owner reference through 0x140AC3B60 and registers the callback 0x140AC4040 for this object with the
// owner's dispatcher (slot 2 of the object at +0xA00 of its context), then drops the reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pTarget, long long nValue);
#pragma intrinsic(_InterlockedExchangeAdd64)

struct Dispatcher_140AC4C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Register(void (*pCallback)(void*), void* pContext);
};

struct Context_140AC4C30
{
    char aUnk000[0xa00];
    Dispatcher_140AC4C30* pDispatcher;      // 0xA00
};

struct Owner_140AC4C30
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long nRefs;                    // 0x08
    char aUnk0C[0x10 - 0x0C];
    Context_140AC4C30* pContext;            // 0x10
};

struct OwnerRef_140AC4C30
{
    Owner_140AC4C30* pOwner;                // 0x00
    volatile long long* pCounter;           // 0x08

    ~OwnerRef_140AC4C30()
    {
        if (pCounter)
            _InterlockedExchangeAdd64(pCounter, 1);
        if (_InterlockedExchangeAdd(&pOwner->nRefs, -1) == 1)
            pOwner->DeleteThis();
    }
};

void sub_0000000140AC4040(void* pContext);   // 0x0000000140AC4040

struct Object_140AC4C30
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) OwnerRef_140AC4C30 GetOwner();   // 0x0000000140AC3B60
    void Attach();
};

// 0x0000000140AC4C30
void Object_140AC4C30::Attach()
{
    OwnerRef_140AC4C30 tOwner = GetOwner();
    tOwner.pOwner->pContext->pDispatcher->Register(sub_0000000140AC4040, this);
}
