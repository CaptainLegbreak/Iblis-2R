extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount14145BD40
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void DeleteThis();
    long nUses;
    long nWeaks;
};
struct WeakRef1414EA370
{
    void* pObject;
    RefCount14145BD40* pRef;
};
typedef void (*Callback14145BD40)(void* pContext, void* pArg, WeakRef1414EA370* pTarget);
struct D2Binding14145BD40Strc
{
    void* pUnused00;
    Callback14145BD40 pfnCallback;
    WeakRef1414EA370 Target;
    void* pUnused20;
    void* pContext;
};

// Calls the bound callback with a temporary weak copy of the target.
// 0x000000014145BD40
void sub_000000014145BD40(D2Binding14145BD40Strc* pBinding, void* pArg)
{
    RefCount14145BD40* pRef = pBinding->Target.pRef;
    void* pObject = pBinding->Target.pObject;
    void* pContext = pBinding->pContext;
    Callback14145BD40 pfnCallback = pBinding->pfnCallback;
    WeakRef1414EA370 Target;
    Target.pObject = pObject;
    Target.pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pfnCallback(pContext, pArg, &Target);
    RefCount14145BD40* pHeld = Target.pRef;
    if (pHeld)
    {
        if (_InterlockedExchangeAdd(&pHeld->nWeaks, -1) == 1)
        {
            pHeld->DeleteThis();
        }
    }
}
