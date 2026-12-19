// Shuts a connection down under its main lock: removes it from the network set and closes its socket, marks it
// closed, wakes the socket thread, then tells its listener (outside the lock) and swaps in a pending listener.
struct CRITICAL_SECTION_14081DCB0
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14081DCB0* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14081DCB0* pCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedExchange)

struct Connection_14081DCB0;
struct Listener_14081DCB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnClosed(Connection_14081DCB0* pConnection, void* pAddress);
};

struct Connection_14081DCB0
{
    virtual void Slot0();
    virtual void Release();

    long volatile nRefCount;                    // 0x08
    char unk0x0C[0x18 - 0x0C];
    long long nSocket;                          // 0x18
    long volatile nState;                       // 0x20
    char unk0x24[0x30 - 0x24];
    Listener_14081DCB0* pListener;              // 0x30
    char unk0x38[0x80 - 0x38];
    char aAddress[0x40];                        // 0x80
    CRITICAL_SECTION_14081DCB0 tListenerLock;   // 0xC0
    int nListenerDepth;                         // 0xE8
    char unk0xEC[4];
    unsigned long long nListenerThread;         // 0xF0
    Listener_14081DCB0* pPendingListener;       // 0xF8
    char unk0x100[0x248 - 0x100];
    CRITICAL_SECTION_14081DCB0 tLock;           // 0x248
};

struct ConnectionSet_140822BE0;
struct Connection_140822BE0;
struct Network_1407C0350
{
    char unk0x00[0x10];
    void* pClient;                              // 0x10
};

extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290
extern unsigned long long g_0000000141D0B570;   // 0x0000000141D0B570
void sub_0000000140822BE0(ConnectionSet_140822BE0* pThis, Connection_140822BE0* pConnection);   // 0x0000000140822BE0
struct Object_14081D3F0;
void sub_000000014081D3F0(Object_14081D3F0* pThis, long long nSocket);   // 0x000000014081D3F0

// 0x000000014081DCB0
void sub_000000014081DCB0(Connection_14081DCB0* pThis)
{
    EnterCriticalSection(&pThis->tLock);
    if (pThis->nSocket >= 0)
    {
        sub_0000000140822BE0((ConnectionSet_140822BE0*)g_0000000141DEA290->pClient, (Connection_140822BE0*)pThis);
        sub_000000014081D3F0((Object_14081D3F0*)pThis, pThis->nSocket);
    }
    _InterlockedExchange(&pThis->nState, 7);
    if (g_0000000141DEA290->pClient)
    {
        const char nWake = 1;
        send(g_0000000141D0B570, &nWake, 1, 0);
    }
    _InterlockedExchangeAdd(&pThis->nRefCount, 1);

    EnterCriticalSection(&pThis->tListenerLock);
    ++pThis->nListenerDepth;
    pThis->nListenerThread = GetCurrentThreadId();
    LeaveCriticalSection(&pThis->tListenerLock);

    Listener_14081DCB0* pListener = pThis->pListener;
    if (pListener && pThis->nSocket >= 0)
    {
        LeaveCriticalSection(&pThis->tLock);
        pListener->OnClosed(pThis, pThis->aAddress);
        EnterCriticalSection(&pThis->tLock);
    }
    pThis->nSocket = -1;

    EnterCriticalSection(&pThis->tListenerLock);
    Listener_14081DCB0* pPending = pThis->pPendingListener;
    --pThis->nListenerDepth;
    if (pPending)
    {
        pThis->pListener = pPending;
        pThis->pPendingListener = 0;
    }
    LeaveCriticalSection(&pThis->tListenerLock);
    LeaveCriticalSection(&pThis->tLock);

    long nRefs = _InterlockedExchangeAdd(&pThis->nRefCount, -1);
    if (nRefs - 1 == 0)
        pThis->Release();
}
