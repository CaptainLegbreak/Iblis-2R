#include <intrin.h>

struct RefCount_14129F950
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

struct Handle_14129F950
{
    void* pObject;
    RefCount_14129F950* pRep;
};

struct Callable_14129F950
{
    void* pUnknown;
    void* pTarget;
};

// The target uses arguments 1 and 4. The two forwarded doubles model unused ABI slots
// without setting up RDX or R8. Their original source types are unknown.
void sub_00000001412974F0(void* pTarget, double fArg1, double fArg2, Handle_14129F950* pHandle);   // 0x00000001412974F0

// Move the incoming handle into the call and clear the object if its reference has expired.
// 0x000000014129F950
void sub_000000014129F950(Callable_14129F950* pThis, double fArg1, double fArg2, Handle_14129F950* pSource)
{
    Handle_14129F950 tHandle;
    tHandle.pObject = pSource->pObject;
    tHandle.pRep = pSource->pRep;
    pSource->pObject = nullptr;
    pSource->pRep = nullptr;
    void* pTarget = pThis->pTarget;
    RefCount_14129F950* pRep = tHandle.pRep;
    if (pRep)
    {
        if (!pRep->TryAcquire())
            tHandle.pObject = nullptr;
        sub_00000001412974F0(pTarget, fArg1, fArg2, &tHandle);
        pRep->Release();
    }
    else
    {
        sub_00000001412974F0(pTarget, fArg1, fArg2, &tHandle);
    }
}
