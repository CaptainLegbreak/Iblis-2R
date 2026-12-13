struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Locked_1414E3120
{
    virtual void Unknown00();
    virtual void* GetState();
    unsigned char aUnknown08[0x8];
    bool bActive;                       // 0x10
    unsigned char aUnknown11[0x57];
    _RTL_SRWLOCK tLock;                 // 0x68
};

void sub_00000001414E1DC0(Locked_1414E3120* pThis, void* pState);   // 0x00000001414E1DC0
void sub_00000001414E2280(Locked_1414E3120* pThis, void* pState);   // 0x00000001414E2280
void sub_00000001414E1A00(Locked_1414E3120* pThis, bool bFlag, void* pState);   // 0x00000001414E1A00

// Under the object's lock, flushes the current state when active, then applies it.
// 0x00000001414E3120
void sub_00000001414E3120(Locked_1414E3120* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    void* pState = pThis->GetState();
    if (pThis->bActive)
    {
        sub_00000001414E1DC0(pThis, pState);
        sub_00000001414E2280(pThis, pState);
    }
    sub_00000001414E1A00(pThis, false, pState);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
