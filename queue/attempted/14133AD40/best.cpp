#include <intrin.h>

struct RefCount_14133AD40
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

struct Handle_14133AD40
{
    void* pObject;
    RefCount_14133AD40* pRep;
};

struct Callable_14133AD40
{
    void* pUnknown;
    void* pTarget;
};

void sub_000000014133A270(void* pTarget, Handle_14133AD40* pHandle);   // 0x000000014133A270

// Move the incoming handle into the call and clear the object if its reference has expired.
// 0x000000014133AD40
void sub_000000014133AD40(Callable_14133AD40* pThis, void* pArg2, void* pArg3, Handle_14133AD40* pSource)
{
    Handle_14133AD40 tHandle;
    tHandle.pObject = pSource->pObject;
    tHandle.pRep = pSource->pRep;
    pSource->pObject = nullptr;
    pSource->pRep = nullptr;
    void* pTarget = pThis->pTarget;
    RefCount_14133AD40* pRep = tHandle.pRep;
    if (pRep)
    {
        if (!pRep->TryAcquire())
            tHandle.pObject = nullptr;
        sub_000000014133A270(pTarget, &tHandle);
        pRep->Release();
    }
    else
    {
        sub_000000014133A270(pTarget, &tHandle);
    }
}
