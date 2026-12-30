#include <intrin.h>

struct RefCount_1412B4290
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

struct Handle_1412B4290
{
    void* pObject;
    RefCount_1412B4290* pRep;
};

struct Callable_1412B4290
{
    void* pUnknown;
    void* pTarget;
};

void sub_00000001412B37C0(void* pTarget, Handle_1412B4290* pHandle, void* x0, Handle_1412B4290* x1);   // 0x00000001412B37C0

// Move the incoming handle into the call and clear the object if its reference has expired.
// 0x00000001412B4290
void sub_00000001412B4290(Callable_1412B4290* pThis, void* pArg2, void* pArg3, Handle_1412B4290* pSource)
{
    Handle_1412B4290 tHandle;
    tHandle.pObject = pSource->pObject;
    tHandle.pRep = pSource->pRep;
    pSource->pObject = nullptr;
    pSource->pRep = nullptr;
    void* pTarget = pThis->pTarget;
    RefCount_1412B4290* pRep = tHandle.pRep;
    if (pRep)
    {
        if (!pRep->TryAcquire())
            tHandle.pObject = nullptr;
        sub_00000001412B37C0(pTarget, &tHandle, pArg3, pSource);
        pRep->Release();
    }
    else
    {
        sub_00000001412B37C0(pTarget, &tHandle, pArg3, pSource);
    }
}
