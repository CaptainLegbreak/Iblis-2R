// Finds the first free slot of a table of 32, under the table's lock, and fills it.
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Lock_140C25E10
{
    _RTL_SRWLOCK tLock;

    Lock_140C25E10() { InitializeSRWLock(&tLock); }
    ~Lock_140C25E10() {}
};
struct LockGuard_140C25E10
{
    Lock_140C25E10& tLock;

    LockGuard_140C25E10(Lock_140C25E10& t) : tLock(t) { AcquireSRWLockExclusive(&tLock.tLock); }
    ~LockGuard_140C25E10() { ReleaseSRWLockExclusive(&tLock.tLock); }
};
void* sub_0000000140C25880(void** ppSlot, void* pArgument);   // 0x0000000140C25880

// 0x0000000140C25E10
void* sub_0000000140C25E10(void** ppSlots, void* pArgument)
{
    static Lock_140C25E10 s_tLock;
    LockGuard_140C25E10 tGuard(s_tLock);
    void* pResult = nullptr;
    for (int i = 0; i < 32; ++i)
    {
        if (!ppSlots[i])
        {
            pResult = sub_0000000140C25880(&ppSlots[i], pArgument);
            break;
        }
    }
    return pResult;
}
