extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* pCondition);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Waiter_B30F50
{
    void* p0;
    void* pLock;
    void* pCondition;
};

thread_local bool t_bWaiting;

// 0x0000000140B30F50
void sub_0000000140B30F50(Waiter_B30F50* pWaiter)
{
    t_bWaiting = false;
    WakeAllConditionVariable(&pWaiter->pCondition);
    ReleaseSRWLockExclusive(&pWaiter->pLock);
}
