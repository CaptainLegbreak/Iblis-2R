#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RefCountBase_14087C3B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

// A shared pointer: the object and its reference count.
struct Handle_1408B51B0
{
    void* pObject;
    RefCountBase_14087C3B0* pRep;

    static void Release(RefCountBase_14087C3B0* pOld)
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
        RefCountBase_14087C3B0* pOld = pRep;
        pObject = 0;
        pRep = 0;
        Release(pOld);
    }
    void MoveFrom(Handle_1408B51B0& other)
    {
        Handle_1408B51B0 tTemp;
        tTemp.pObject = other.pObject;
        tTemp.pRep = other.pRep;
        other.pObject = 0;
        other.pRep = 0;
        void* pSwapObject = pObject;
        pObject = tTemp.pObject;
        tTemp.pObject = pSwapObject;
        RefCountBase_14087C3B0* pSwapRep = pRep;
        pRep = tTemp.pRep;
        tTemp.pRep = pSwapRep;
        Release(tTemp.pRep);
    }
};
Handle_1408B51B0* sub_00000001408B51B0(Handle_1408B51B0* pHandle);   // 0x00000001408B51B0
void sub_0000000140954F20(void* pObject);   // 0x0000000140954F20

struct Owner_14087C3B0
{
    char aUnk00[0x24F58];
    _RTL_SRWLOCK tLock;                     // 0x24F58
    Handle_1408B51B0* pHandles;             // 0x24F60
    unsigned long long nHandles;            // 0x24F68
};

// Removes the handle's object from the owner's list (the last entry fills its slot), lets 0x140954F20 finish it and
// drops the handle.
// 0x000000014087C3B0
void sub_000000014087C3B0(Owner_14087C3B0* pThis, Handle_1408B51B0* pHandle)
{
    if (!pHandle->pObject)
        return;
    AcquireSRWLockExclusive(&pThis->tLock);
    Handle_1408B51B0* p = pThis->pHandles;
    Handle_1408B51B0* pEnd = pThis->pHandles + pThis->nHandles;
    while (p != pEnd && p->pObject != pHandle->pObject)
        ++p;
    if (p != pEnd)
    {
        Handle_1408B51B0* pLast = pEnd - 1;
        if (p != pLast)
            p->MoveFrom(*pLast);
        --pThis->nHandles;
        sub_00000001408B51B0(pLast);
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_0000000140954F20(pHandle->pObject);
    pHandle->Reset();
}
