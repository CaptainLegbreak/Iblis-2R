// Unlocks a guarded handle: takes the timed lock, hands a strong copy of the handle to its target, then leaves the
// critical section that the handle points at.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct RefCount_140080350
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140080350(RefCount_140080350* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Target_140080350;

// A weak reference to a lock, made strong on copy, plus the target it guards.
struct Handle_140080350
{
    _RTL_CRITICAL_SECTION* pLock;   // 0x00
    RefCount_140080350* pRep;       // 0x08
    Target_140080350* pTarget;      // 0x10

    Handle_140080350(const Handle_140080350& tOther)
    {
        pLock = tOther.pLock;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_140080350(pRep))
        {
            pLock = nullptr;
        }
        pTarget = tOther.pTarget;
    }
};

void sub_0000000140080280(Handle_140080350* pUnused, Handle_140080350* pHandle);   // 0x0000000140080280
void sub_00000001407591F0(Target_140080350* pTarget, Handle_140080350 tHandle);   // 0x00000001407591F0

// 0x0000000140080350
void sub_0000000140080350(Handle_140080350* pHandle)
{
    sub_0000000140080280(pHandle, pHandle);
    Target_140080350* pTarget = pHandle->pTarget;
    sub_00000001407591F0(pTarget, *pHandle);
    LeaveCriticalSection(pHandle->pLock);
}
