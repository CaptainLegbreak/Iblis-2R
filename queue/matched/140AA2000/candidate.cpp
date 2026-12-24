// iblis: eh:sc
// Unlocks the shared record a guard holds and drops the guard's use of it.
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_140AA2000
{
    char unk0x00[0x10];
    void* pLock;                            // 0x10
    char unk0x18[8];
    volatile long nUses;                    // 0x20
};
void sub_0000000140AA3D00(Shared_140AA2000* pShared) noexcept;   // 0x0000000140AA3D00
struct Guard_140AA2000
{
    Shared_140AA2000* pShared;            // 0x00
};

// 0x0000000140AA2000
void sub_0000000140AA2000(Guard_140AA2000* pGuard) noexcept
{
    if (pGuard->pShared)
    {
        ReleaseSRWLockExclusive(&pGuard->pShared->pLock);
        Shared_140AA2000* pShared = pGuard->pShared;
        if (pShared && _InterlockedExchangeAdd(&pShared->nUses, -1) == 0)
            sub_0000000140AA3D00(pShared);
    }
}
