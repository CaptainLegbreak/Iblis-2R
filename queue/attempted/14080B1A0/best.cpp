#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RefCountBase_14080B1A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct Handle_140843DB0
{
    void* pObject;
    RefCountBase_14080B1A0* pRep;

    static void Release(RefCountBase_14080B1A0* pOld)
    {
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
    void Reset()
    {
        RefCountBase_14080B1A0* pOld = pRep;
        pObject = 0;
        pRep = 0;
        Release(pOld);
    }
    void MoveFrom(Handle_140843DB0& other)
    {
        Handle_140843DB0 tTemp;
        tTemp.pObject = other.pObject;
        tTemp.pRep = other.pRep;
        other.pObject = 0;
        other.pRep = 0;
        void* pSwapObject = pObject;
        pObject = tTemp.pObject;
        tTemp.pObject = pSwapObject;
        RefCountBase_14080B1A0* pSwapRep = pRep;
        pRep = tTemp.pRep;
        tTemp.pRep = pSwapRep;
        Release(tTemp.pRep);
    }
};
Handle_140843DB0* sub_0000000140843DB0(Handle_140843DB0* pHandle);   // 0x0000000140843DB0
void sub_00000001408E2210(void* pObject);   // 0x00000001408E2210

struct Owner_14080B1A0
{
    char aUnk00[0x24F58];
    _RTL_SRWLOCK tLock;                     // 0x24F58
    Handle_140843DB0* pHandles;             // 0x24F60
    unsigned long long nHandles;            // 0x24F68
};

// Removes the handle's object from the owner's list (the last entry fills its slot), lets 0x1408E2210 finish it and
// drops the handle.
// 0x000000014080B1A0
void sub_000000014080B1A0(Owner_14080B1A0* pThis, Handle_140843DB0* pHandle)
{
    if (!pHandle->pObject)
        return;
    AcquireSRWLockExclusive(&pThis->tLock);
    Handle_140843DB0* p = pThis->pHandles;
    Handle_140843DB0* pEnd = pThis->pHandles + pThis->nHandles;
    while (p != pEnd && p->pObject != pHandle->pObject)
        ++p;
    if (p != pEnd)
    {
        Handle_140843DB0* pLast = pEnd - 1;
        if (p != pLast)
            p->MoveFrom(*pLast);
        --pThis->nHandles;
        sub_0000000140843DB0(pLast);
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_00000001408E2210(pHandle->pObject);
    pHandle->Reset();
}
