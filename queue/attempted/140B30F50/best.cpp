extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(void* pCondition);

struct Waiter_B30F50
{
    void* p0;
    void* pCondition;
    void* pLock;
};

thread_local bool t_bWaiting;

// 0x0000000140B30F50
void sub_0000000140B30F50(Waiter_B30F50* pWaiter)
{
    t_bWaiting = false;
    ReleaseSRWLockExclusive(&pWaiter->pLock);
    WakeConditionVariable(&pWaiter->pCondition);
}
