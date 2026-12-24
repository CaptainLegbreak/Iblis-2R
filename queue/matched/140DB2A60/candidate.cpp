struct CriticalSection_140DB2A60 { void* aWords[5]; };
struct ConditionVariable_140DB2A60 { void* pPtr; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_140DB2A60* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_140DB2A60* pSection);
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(ConditionVariable_140DB2A60* pVariable);

struct Flags_140DB2A60
{
    char pad00[0xB8];
    int bSignalled;                         // 0xB8
};

struct Shared_140DB2A60
{
    char pad00[0x48];
    CriticalSection_140DB2A60 tLock;        // 0x48
    ConditionVariable_140DB2A60 tWake;      // 0x70
};

struct Worker_140DB2A60
{
    char pad00[0x18];
    Shared_140DB2A60* pShared;              // 0x18
};

struct State_140DB2A60
{
    char pad0000[0x47E8];
    CriticalSection_140DB2A60* pLock;       // 0x47E8
    char pad47F0[0x4818 - 0x47F0];
    int bThreaded;                          // 0x4818
    char pad481C[4];
    Flags_140DB2A60* pFlags;                // 0x4820
    Worker_140DB2A60* pWorker;              // 0x4828
    char pad4830[0x4EC0 - 0x4830];
    int bDone;                              // 0x4EC0
};

// Runs one read step of the stream and records the result; signals the worker when it has to take over.
int sub_0000000140DBD9A0(State_140DB2A60* pState, unsigned long long nSize, unsigned long long* pPosition);   // 0x0000000140DBD9A0

struct Reader_140DB2A60
{
    State_140DB2A60* pState;                // 0x00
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
// 0x0000000140DB2A60
int sub_0000000140DB2A60(Reader_140DB2A60* pReader)
{
    unsigned long long nPosition = pReader->nStart;
    int nResult = sub_0000000140DBD9A0(pReader->pState, pReader->nSize, &nPosition);
    pReader->nResult = nResult;
    pReader->nPosition = nPosition;
    State_140DB2A60* pState = pReader->pState;
    if (pState->bThreaded)
    {
        if (nResult || pReader->nSize - 1 + pReader->nStart > nPosition)
        {
            CriticalSection_140DB2A60* pLock = pState->pLock;
            Worker_140DB2A60* pWorker = pState->pWorker;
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
