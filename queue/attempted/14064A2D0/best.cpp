// Destroys a locked shared reference: unlocks the lock if held, then drops the shared reference (destroying the shared state on the last one).

extern "C" long __cdecl _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RefCount_14064A2D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};

struct LockedRef_14064A2D0
{
    void* pObject;                              // 0x00
    RefCount_14064A2D0* pRef;                   // 0x08
    _RTL_SRWLOCK* pLock;                        // 0x10
    bool bLocked;                               // 0x18
};

// 0x000000014064A2D0
void sub_000000014064A2D0(LockedRef_14064A2D0* pThis)
{
    if (pThis->bLocked)
        ReleaseSRWLockExclusive(pThis->pLock);
    RefCount_14064A2D0* pRef = pThis->pRef;
    if (pRef)
    {
        if (_InterlockedDecrement(&pRef->nUses) == 0)
        {
            pRef->Destroy();
            if (_InterlockedDecrement(&pRef->nWeaks) == 0)
                pRef->DeleteThis();
        }
    }
}
