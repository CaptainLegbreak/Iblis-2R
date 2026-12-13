extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount1414EA370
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
    RefCount1414EA370* pRef;
};
typedef void (*Callback1414EA370)(void* pContext, void* pArg, WeakRef1414EA370* pTarget);
struct D2Binding1414EA370Strc
{
    void* pUnused00;
    Callback1414EA370 pfnCallback;
    WeakRef1414EA370 Target;
    void* pUnused20;
    void* pContext;
};

// Calls the bound callback with a temporary weak copy of the target.
// 0x00000001414EA370
void sub_00000001414EA370(D2Binding1414EA370Strc* pBinding, void* pArg)
{
    RefCount1414EA370* pRef = pBinding->Target.pRef;
    void* pObject = pBinding->Target.pObject;
    void* pContext = pBinding->pContext;
    Callback1414EA370 pfnCallback = pBinding->pfnCallback;
    WeakRef1414EA370 Target;
    Target.pObject = pObject;
    Target.pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pfnCallback(pContext, pArg, &Target);
    RefCount1414EA370* pHeld = Target.pRef;
    if (pHeld)
    {
        if (_InterlockedExchangeAdd(&pHeld->nWeaks, -1) == 1)
        {
            pHeld->DeleteThis();
        }
    }
}
