struct CriticalSection_140E36D30 { void* aWords[5]; };
struct ConditionVariable_140E36D30 { void* pPtr; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_140E36D30* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_140E36D30* pSection);
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(ConditionVariable_140E36D30* pVariable);

struct Flags_140E36D30
{
    char pad00[0xB8];
    int bSignalled;                         // 0xB8
};

struct Shared_140E36D30
{
    char pad00[0x48];
    CriticalSection_140E36D30 tLock;        // 0x48
    ConditionVariable_140E36D30 tWake;      // 0x70
};

struct Worker_140E36D30
{
    char pad00[0x18];
    Shared_140E36D30* pShared;              // 0x18
};

struct State_140E36D30
{
    char pad0000[0x47E8];
    CriticalSection_140E36D30* pLock;       // 0x47E8
    char pad47F0[0x4818 - 0x47F0];
    int bThreaded;                          // 0x4818
    char pad481C[4];
    Flags_140E36D30* pFlags;                // 0x4820
    Worker_140E36D30* pWorker;              // 0x4828
    char pad4830[0x4EC0 - 0x4830];
    int bDone;                              // 0x4EC0
};

// Runs one read step of the stream and records the result; signals the worker when it has to take over.
int sub_0000000140E41C70(State_140E36D30* pState, unsigned long long nSize, unsigned long long* pPosition);   // 0x0000000140E41C70

struct Reader_140E36D30
{
    State_140E36D30* pState;                // 0x00
    unsigned long long nStart;              // 0x08
    unsigned long long nPosition;           // 0x10
    unsigned long long nSize;               // 0x18
    char pad20[8];
    int nResult;                            // 0x28
    char pad2C[0x78 - 0x2C];
    int bHandedOff;                         // 0x78
};

// Reads the next part; returns whether the reader may carry on by itself. With a worker thread, a failed step or one
// that stopped short hands the rest over to the worker and wakes it.
// 0x0000000140E36D30
int sub_0000000140E36D30(Reader_140E36D30* pReader)
{
    unsigned long long nPosition = pReader->nStart;
    int nResult = sub_0000000140E41C70(pReader->pState, pReader->nSize, &nPosition);
    pReader->nResult = nResult;
    pReader->nPosition = nPosition;
    State_140E36D30* pState = pReader->pState;
    if (pState->bThreaded)
    {
        if (nResult || pReader->nSize - 1 + pReader->nStart > nPosition)
        {
            CriticalSection_140E36D30* pLock = pState->pLock;
            Worker_140E36D30* pWorker = pState->pWorker;
            EnterCriticalSection(&pWorker->pShared->tLock);
            pReader->bHandedOff = 1;
            EnterCriticalSection(pLock);
            pReader->pState->pFlags->bSignalled = 1;
            LeaveCriticalSection(pLock);
            pReader->pState->bDone = 1;
            WakeConditionVariable(&pWorker->pShared->tWake);
            LeaveCriticalSection(&pWorker->pShared->tLock);
            return 0;
        }
    }
    else if (nResult)
    {
        pState->pFlags->bSignalled = 1;
        pReader->pState->bDone = 1;
    }
    return pReader->nResult == 0;
}
