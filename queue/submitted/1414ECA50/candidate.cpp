struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Queue_1414ECA50
{
    char pad00[0x10];                       // 0x00
    unsigned long long nPending;            // 0x10
    unsigned long long nActive;             // 0x18
};

struct Worker_1414ECA50
{
    char pad00[0x28];                       // 0x00
    CRITICAL_SECTION tLock;                 // 0x28
    Queue_1414ECA50* pRequests;             // 0x50
    char pad58[8];                          // 0x58
    Queue_1414ECA50* pResults;              // 0x60
};

// 0x00000001414ECA50
bool sub_00000001414ECA50(Worker_1414ECA50* pWorker)
{
    EnterCriticalSection(&pWorker->tLock);
    const bool bIdle = !pWorker->pRequests->nPending && !pWorker->pResults->nActive;
    LeaveCriticalSection(&pWorker->tLock);
    return bIdle;
}
