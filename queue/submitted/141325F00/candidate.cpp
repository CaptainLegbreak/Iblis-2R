#include <intrin.h>

struct RefCount_141325F00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;
    volatile long nWeaks;

    bool TryAcquire()
    {
        _ReadWriteBarrier(); // Finish the move before reading the shared count.
        long nCount = nUses;
        while (nCount)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Handle_141325F00
{
    void* pObject;
    RefCount_141325F00* pRep;
};

struct Callable_141325F00
{
    void* pUnknown;
    void* pTarget;
};

// The target uses arguments 1 and 4. The two forwarded doubles model unused ABI slots
// without setting up RDX or R8. Their original source types are unknown.
void sub_000000014131DAA0(void* pTarget, double fArg1, double fArg2, Handle_141325F00* pHandle);   // 0x000000014131DAA0

// Move the incoming handle into the call and clear the object if its reference has expired.
// 0x0000000141325F00
void sub_0000000141325F00(Callable_141325F00* pThis, double fArg1, double fArg2, Handle_141325F00* pSource)
{
    Handle_141325F00 tHandle;
    tHandle.pObject = pSource->pObject;
    tHandle.pRep = pSource->pRep;
    pSource->pObject = nullptr;
    pSource->pRep = nullptr;
    void* pTarget = pThis->pTarget;
    RefCount_141325F00* pRep = tHandle.pRep;
    if (pRep)
    {
        if (!pRep->TryAcquire())
            tHandle.pObject = nullptr;
        sub_000000014131DAA0(pTarget, fArg1, fArg2, &tHandle);
        pRep->Release();
    }
    else
    {
        sub_000000014131DAA0(pTarget, fArg1, fArg2, &tHandle);
    }
}
