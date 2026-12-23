// Finds the first free slot of a table of 32, under the table's lock, and fills it.
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Lock_140CA1920
{
    _RTL_SRWLOCK tLock;

    Lock_140CA1920() { InitializeSRWLock(&tLock); }
    ~Lock_140CA1920() {}
};
struct LockGuard_140CA1920
{
    Lock_140CA1920& tLock;

    LockGuard_140CA1920(Lock_140CA1920& t) : tLock(t) { AcquireSRWLockExclusive(&tLock.tLock); }
    ~LockGuard_140CA1920() { ReleaseSRWLockExclusive(&tLock.tLock); }
};
void* sub_0000000140CA1390(void** ppSlot, void* pArgument);   // 0x0000000140CA1390

// 0x0000000140CA1920
void* sub_0000000140CA1920(void** ppSlots, void* pArgument)
{
    static Lock_140CA1920 s_tLock;
    LockGuard_140CA1920 tGuard(s_tLock);
    void* pResult = nullptr;
    for (int i = 0; i < 32; ++i)
    {
        if (!ppSlots[i])
        {
            pResult = sub_0000000140CA1390(&ppSlots[i], pArgument);
            break;
        }
    }
    return pResult;
}
