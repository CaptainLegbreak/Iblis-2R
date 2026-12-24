struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Queue_14145E420
{
    char pad00[0x10];                       // 0x00
    unsigned long long nPending;            // 0x10
    unsigned long long nActive;             // 0x18
};

struct Worker_14145E420
{
    char pad00[0x28];                       // 0x00
    CRITICAL_SECTION tLock;                 // 0x28
    Queue_14145E420* pRequests;             // 0x50
    char pad58[8];                          // 0x58
    Queue_14145E420* pResults;              // 0x60
};

// 0x000000014145E420
bool sub_000000014145E420(Worker_14145E420* pWorker)
{
    EnterCriticalSection(&pWorker->tLock);
    const bool bIdle = !pWorker->pRequests->nPending && !pWorker->pResults->nActive;
    LeaveCriticalSection(&pWorker->tLock);
    return bIdle;
}
