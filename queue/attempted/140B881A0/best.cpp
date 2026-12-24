// Sends a three-field request to the registry's service when it is running and waits for it; true when it answered 2.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE220[];   // 0x00000001416DE220
struct String_00000001400376C0;

struct Service_140B881A0
{
    char unk0x00[0xA8];
    int nId;                                // 0xA8
    char unk0xAC[0xF0 - 0xAC];
    char tQueue[0x50819C - 0xF0];           // 0xF0
    int nState;                             // 0x50819C
};

struct Request_140B881A0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    int nSource;                            // 0x18
    int nService;                           // 0x1C
    int nTimeout;                           // 0x20

    ~Request_140B881A0()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Counter_140B881A0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    unsigned long long nCount;              // 0x08
    void* hSemaphore;                       // 0x10
};

struct CounterHold_140B881A0
{
    Counter_140B881A0* pCounter;            // 0x00
    bool bHeld;                             // 0x08

    ~CounterHold_140B881A0()
    {
        if (bHeld)
        {
            Counter_140B881A0* p = pCounter;
            AcquireSRWLockExclusive(&p->tLock);
            if (--p->nCount == 0)
                ReleaseSemaphore(p->hSemaphore, 1, nullptr);
            ReleaseSRWLockExclusive(&p->tLock);
        }
    }
};

struct SignalHold_140B881A0
{
    Counter_140B881A0* pCounter;            // 0x00
    bool bHeld;                             // 0x08

    ~SignalHold_140B881A0()
    {
        if (bHeld)
            ReleaseSemaphore(pCounter->hSemaphore, 1, nullptr);
    }
};

struct Wait_140B881A0
{
    CounterHold_140B881A0 tCounter;         // 0x00
    SignalHold_140B881A0 tSignal;           // 0x10
    int nState;                             // 0x20
    int nKind;                              // 0x24
    bool bDone;                             // 0x28
};

int sub_0000000140BCA5B0(void* pQueue, Request_140B881A0* pRequest, String_00000001400376C0* pName, Wait_140B881A0* pWait, bool bArg);   // 0x0000000140BCA5B0

inline Service_140B881A0* Service_140B881A0_Get(Registry_140B8B7B0* pRegistry)
{
    return *(Service_140B881A0**)((char*)pRegistry + 0x50B4A8);
}

// 0x0000000140B881A0
bool sub_0000000140B881A0(void* pSource, String_00000001400376C0* pName)
{
    Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    if (!Service_140B881A0_Get(pRegistry) || Service_140B881A0_Get(pRegistry)->nState != 1)
        return false;
    Service_140B881A0* pService = Service_140B881A0_Get(pRegistry);

    Request_140B881A0 tRequest;
    tRequest.pMetadata = nullptr;
    tRequest.nHasBits = 0;
    tRequest.nCachedSize = 0;
    tRequest.pVtbl = g_00000001416DE220;
    tRequest.nSource = (int)(long long)pSource;
    tRequest.nService = pService->nId;
    tRequest.nHasBits = 7;
    tRequest.nTimeout = 100;

    Wait_140B881A0 tWait = { { nullptr, false }, { nullptr, false }, pService->nState, 2, false };
    return sub_0000000140BCA5B0(pService->tQueue, &tRequest, pName, &tWait, false) == 2;
}
