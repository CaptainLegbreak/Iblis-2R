// iblis: tls:exe
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* pCondition);

struct Waiter_B30F50
{
    void* p0;
    void* pCondition;                       // 0x08
    void* pLock;                            // 0x10
};

thread_local bool t_bWaiting;

// 0x0000000140AB6F90
void sub_0000000140AB6F90(Waiter_B30F50* pWaiter)
{
    t_bWaiting = false;
    ReleaseSRWLockExclusive(&pWaiter->pLock);
    WakeAllConditionVariable(&pWaiter->pCondition);
}
