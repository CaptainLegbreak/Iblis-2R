#include <intrin.h>

struct RefCount_1412A53F0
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

struct Handle_1412A53F0
{
    void* pObject;
    RefCount_1412A53F0* pRep;
};

struct Callable_1412A53F0
{
    void* pUnknown;
    void* pTarget;
};

// The target uses arguments 1 and 4. The two forwarded doubles model unused ABI slots
// without setting up RDX or R8. Their original source types are unknown.
void sub_00000001412A4AC0(void* pTarget, double fArg1, double fArg2, Handle_1412A53F0* pHandle);   // 0x00000001412A4AC0

// Move the incoming handle into the call and clear the object if its reference has expired.
// 0x00000001412A53F0
void sub_00000001412A53F0(Callable_1412A53F0* pThis, double fArg1, double fArg2, Handle_1412A53F0* pSource)
{
    Handle_1412A53F0 tHandle;
    tHandle.pObject = pSource->pObject;
    tHandle.pRep = pSource->pRep;
    pSource->pObject = nullptr;
    pSource->pRep = nullptr;
    void* pTarget = pThis->pTarget;
    RefCount_1412A53F0* pRep = tHandle.pRep;
    if (pRep)
    {
        if (!pRep->TryAcquire())
            tHandle.pObject = nullptr;
        sub_00000001412A4AC0(pTarget, fArg1, fArg2, &tHandle);
        pRep->Release();
    }
    else
    {
        sub_00000001412A4AC0(pTarget, fArg1, fArg2, &tHandle);
    }
}
