// Runs the step at 0x140B33FE0 on the request, then, under the owner's exclusive lock, finishes the job through
// 0x140B47F30, drops the owner's pending count and wakes one waiter.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
// Slot 0x1415DC580 is WakeConditionVariable: in the runtime's cond.obj the two one-line thunks `add rcx,8; jmp [slot]`
// are stl_condition_variable_win7::notify_all (slot 0x1415DC578) and ::notify_one (slot 0x1415DC580); runtime
// objects lay out C++ methods in mangled-name order (211 of 219 neighbouring pairs), so notify_all comes first.
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(void* pCondition);
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Owner_140B484F0
{
    char aUnk000[0x138];
    void* pCondition;                       // 0x138
    volatile long nPending;                 // 0x140
    char aUnk144[0x160 - 0x144];
    void* pLock;                            // 0x160
};

struct LockGuard_140B484F0
{
    void* pLock;
    LockGuard_140B484F0(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B484F0() { ReleaseSRWLockExclusive(pLock); }
};

void sub_0000000140B33FE0(void* pTarget, void* pArg);   // 0x0000000140B33FE0
void sub_0000000140B47F30(Owner_140B484F0* pOwner, void* pItem, void* pResult);   // 0x0000000140B47F30

struct Job_140B484F0
{
    Owner_140B484F0* pOwner;                // 0x00
    void* pItem;                            // 0x08
    char aUnk10[0x18 - 0x10];
    char aResult[1];                        // 0x18

    void Finish(char* pRequest, void* pArg);
};

// 0x0000000140B484F0
void Job_140B484F0::Finish(char* pRequest, void* pArg)
{
    sub_0000000140B33FE0(pRequest + 8, pArg);
    Owner_140B484F0* pLocal = pOwner;
    LockGuard_140B484F0 tGuard(&pLocal->pLock);
    sub_0000000140B47F30(pLocal, pItem, aResult);
    _InterlockedExchangeAdd(&pLocal->nPending, -1);
    WakeConditionVariable(&pLocal->pCondition);
}
