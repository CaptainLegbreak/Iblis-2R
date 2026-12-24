struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Locked_141454AF0
{
    virtual void Unknown00();
    virtual void* GetState();
    unsigned char aUnknown08[0x8];
    bool bActive;                       // 0x10
    unsigned char aUnknown11[0x57];
    _RTL_SRWLOCK tLock;                 // 0x68
};

void sub_0000000141453790(Locked_141454AF0* pThis, void* pState);   // 0x0000000141453790
void sub_0000000141453C50(Locked_141454AF0* pThis, void* pState);   // 0x0000000141453C50
void sub_00000001414533D0(Locked_141454AF0* pThis, bool bFlag, void* pState);   // 0x00000001414533D0

// Under the object's lock, flushes the current state when active, then applies it.
// 0x0000000141454AF0
void sub_0000000141454AF0(Locked_141454AF0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    void* pState = pThis->GetState();
    if (pThis->bActive)
    {
        sub_0000000141453790(pThis, pState);
        sub_0000000141453C50(pThis, pState);
    }
    sub_00000001414533D0(pThis, false, pState);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
