// Waits until the signal reaches state 1, then marks it consumed (2) and wakes the other side.
struct _RTL_CRITICAL_SECTION { unsigned char aOpaque[0x28]; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) int SleepConditionVariableCS(_RTL_CONDITION_VARIABLE* pVariable, _RTL_CRITICAL_SECTION* pSection, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) void WakeAllConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);   // 0x00000001415DC580

struct sub_0000000140E40D80_Sync
{
    _RTL_CRITICAL_SECTION tSection;         // 0x00
    _RTL_CONDITION_VARIABLE tCondition;     // 0x28
};

struct sub_0000000140E40D80_Waiter
{
    sub_0000000140E40D80_Sync* pSync;       // 0x00
    int nState;                             // 0x08
};

// 0x0000000140E40D80
void sub_0000000140E40D80(sub_0000000140E40D80_Waiter* pThis)
{
    if (!pThis->pSync)
        return;

    EnterCriticalSection(&pThis->pSync->tSection);
    if (pThis->nState >= 1)
    {
        while (pThis->nState != 1)
            SleepConditionVariableCS(&pThis->pSync->tCondition, &pThis->pSync->tSection, 0xFFFFFFFF);
        pThis->nState = 2;
        WakeAllConditionVariable(&pThis->pSync->tCondition);
    }
    LeaveCriticalSection(&pThis->pSync->tSection);
}
