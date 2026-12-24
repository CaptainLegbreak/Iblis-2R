#include <intrin.h>

struct RefCount_14129FA20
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

struct Handle_14129FA20
{
    void* pObject;
    RefCount_14129FA20* pRep;
};

struct Callable_14129FA20
{
    void* pUnknown;
    void* pTarget;
};

// The target uses arguments 1 and 4. The two forwarded doubles model unused ABI slots
// without setting up RDX or R8. Their original source types are unknown.
void sub_0000000141297200(void* pTarget, double fArg1, double fArg2, Handle_14129FA20* pHandle);   // 0x0000000141297200

// Move the incoming handle into the call and clear the object if its reference has expired.
// 0x000000014129FA20
void sub_000000014129FA20(Callable_14129FA20* pThis, double fArg1, double fArg2, Handle_14129FA20* pSource)
{
    Handle_14129FA20 tHandle;
    tHandle.pObject = pSource->pObject;
    tHandle.pRep = pSource->pRep;
    pSource->pObject = nullptr;
    pSource->pRep = nullptr;
    void* pTarget = pThis->pTarget;
    RefCount_14129FA20* pRep = tHandle.pRep;
    if (pRep)
    {
        if (!pRep->TryAcquire())
            tHandle.pObject = nullptr;
        sub_0000000141297200(pTarget, fArg1, fArg2, &tHandle);
        pRep->Release();
    }
    else
    {
        sub_0000000141297200(pTarget, fArg1, fArg2, &tHandle);
    }
}
