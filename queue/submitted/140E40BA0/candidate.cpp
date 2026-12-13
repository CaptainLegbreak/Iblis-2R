struct CRITICAL_SECTION { char aData[0x28]; };
struct CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableCS(CONDITION_VARIABLE* pConditionVariable, CRITICAL_SECTION* pCriticalSection, unsigned long dwMilliseconds);

struct sub_0000000140E40BA0_Lock
{
    CRITICAL_SECTION tSection;                      // 0x00
    CONDITION_VARIABLE tCondition;                  // 0x28
};

struct sub_0000000140E40BA0_Waiter
{
    sub_0000000140E40BA0_Lock* pLock;               // 0x00
    int nState;                                     // 0x08
    char pad0x0C[0x1C];
    int nResult;                                    // 0x28
};

// 0x0000000140E40BA0
int sub_0000000140E40BA0(sub_0000000140E40BA0_Waiter* pWaiter)
{
    if (pWaiter->pLock)
    {
        EnterCriticalSection(&pWaiter->pLock->tSection);
        if (pWaiter->nState >= 2)
        {
            do
            {
                SleepConditionVariableCS(&pWaiter->pLock->tCondition, &pWaiter->pLock->tSection, 0xFFFFFFFF);
            } while (pWaiter->nState != 1);
        }
        LeaveCriticalSection(&pWaiter->pLock->tSection);
    }
    return pWaiter->nResult == 0;
}
