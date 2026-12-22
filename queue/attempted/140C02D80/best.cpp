// Sends a three-field request to the registry's service when it is running and waits for it; true when it answered 2.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
struct String_0000000140037770;

struct Service_140C02D80
{
    char unk0x00[0xA8];
    int nId;                                // 0xA8
    char unk0xAC[0xF0 - 0xAC];
    char tQueue[0x50819C - 0xF0];           // 0xF0
    int nState;                             // 0x50819C
};

struct Request_140C02D80
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    int nSource;                            // 0x18
    int nService;                           // 0x1C
    int nTimeout;                           // 0x20

    ~Request_140C02D80()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Counter_140C02D80
{
    _RTL_SRWLOCK tLock;                     // 0x00
    unsigned long long nCount;              // 0x08
    void* hSemaphore;                       // 0x10
};

struct CounterHold_140C02D80
{
    Counter_140C02D80* pCounter;            // 0x00
    bool bHeld;                             // 0x08

    ~CounterHold_140C02D80()
    {
        if (bHeld)
        {
            Counter_140C02D80* p = pCounter;
            AcquireSRWLockExclusive(&p->tLock);
            if (--p->nCount == 0)
                ReleaseSemaphore(p->hSemaphore, 1, nullptr);
            ReleaseSRWLockExclusive(&p->tLock);
        }
    }
};

struct SignalHold_140C02D80
{
    Counter_140C02D80* pCounter;            // 0x00
    bool bHeld;                             // 0x08

    ~SignalHold_140C02D80()
    {
        if (bHeld)
            ReleaseSemaphore(pCounter->hSemaphore, 1, nullptr);
    }
};

struct Wait_140C02D80
{
    CounterHold_140C02D80 tCounter;         // 0x00
    SignalHold_140C02D80 tSignal;           // 0x10
    int nState;                             // 0x20
    int nKind;                              // 0x24
    bool bDone;                             // 0x28
};

int sub_0000000140C459E0(void* pQueue, Request_140C02D80* pRequest, String_0000000140037770* pName, Wait_140C02D80* pWait, bool bArg);   // 0x0000000140C459E0

inline Service_140C02D80* Service_140C02D80_Get(Registry_140C062C0* pRegistry)
{
    return *(Service_140C02D80**)((char*)pRegistry + 0x50B4A8);
}

// 0x0000000140C02D80
bool sub_0000000140C02D80(void* pSource, String_0000000140037770* pName)
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    if (!Service_140C02D80_Get(pRegistry) || Service_140C02D80_Get(pRegistry)->nState != 1)
        return false;
    Service_140C02D80* pService = Service_140C02D80_Get(pRegistry);

    Request_140C02D80 tRequest;
    tRequest.pMetadata = nullptr;
    tRequest.nHasBits = 0;
    tRequest.nCachedSize = 0;
    tRequest.pVtbl = g_00000001417CBF80;
    tRequest.nSource = (int)(long long)pSource;
    tRequest.nService = pService->nId;
    tRequest.nHasBits = 7;
    tRequest.nTimeout = 100;

    Wait_140C02D80 tWait = { { nullptr, false }, { nullptr, false }, pService->nState, 2, false };
    return sub_0000000140C459E0(pService->tQueue, &tRequest, pName, &tWait, false) == 2;
}
