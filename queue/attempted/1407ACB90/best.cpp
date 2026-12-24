// Shuts a connection down under its main lock: removes it from the network set and closes its socket, marks it
// closed, wakes the socket thread, then tells its listener (outside the lock) and swaps in a pending listener.
struct CRITICAL_SECTION_1407ACB90
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1407ACB90* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1407ACB90* pCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedExchange)

struct Connection_1407ACB90;
struct Listener_1407ACB90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnClosed(Connection_1407ACB90* pConnection, void* pAddress);
};

struct Connection_1407ACB90
{
    virtual void Slot0();
    virtual void Release();

    long volatile nRefCount;                    // 0x08
    char unk0x0C[0x18 - 0x0C];
    long long nSocket;                          // 0x18
    long volatile nState;                       // 0x20
    char unk0x24[0x30 - 0x24];
    Listener_1407ACB90* pListener;              // 0x30
    char unk0x38[0x80 - 0x38];
    char aAddress[0x40];                        // 0x80
    CRITICAL_SECTION_1407ACB90 tListenerLock;   // 0xC0
    int nListenerDepth;                         // 0xE8
    char unk0xEC[4];
    unsigned long long nListenerThread;         // 0xF0
    Listener_1407ACB90* pPendingListener;       // 0xF8
    char unk0x100[0x248 - 0x100];
    CRITICAL_SECTION_1407ACB90 tLock;           // 0x248
};

struct ConnectionSet_1407B1AC0;
struct Connection_1407B1AC0;
struct Network_14074FB60
{
    char unk0x00[0x10];
    void* pClient;                              // 0x10
};

extern Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088
extern unsigned long long g_0000000141C1C330;   // 0x0000000141C1C330
void sub_00000001407B1AC0(ConnectionSet_1407B1AC0* pThis, Connection_1407B1AC0* pConnection);   // 0x00000001407B1AC0
struct Object_1407AC2D0;
void sub_00000001407AC2D0(Object_1407AC2D0* pThis, long long nSocket);   // 0x00000001407AC2D0

// 0x00000001407ACB90
void sub_00000001407ACB90(Connection_1407ACB90* pThis)
{
    EnterCriticalSection(&pThis->tLock);
    if (pThis->nSocket >= 0)
    {
        sub_00000001407B1AC0((ConnectionSet_1407B1AC0*)g_0000000141CFB088->pClient, (Connection_1407B1AC0*)pThis);
        sub_00000001407AC2D0((Object_1407AC2D0*)pThis, pThis->nSocket);
    }
    _InterlockedExchange(&pThis->nState, 7);
    if (g_0000000141CFB088->pClient)
    {
        const char nWake = 1;
        send(g_0000000141C1C330, &nWake, 1, 0);
    }
    _InterlockedExchangeAdd(&pThis->nRefCount, 1);

    EnterCriticalSection(&pThis->tListenerLock);
    ++pThis->nListenerDepth;
    pThis->nListenerThread = GetCurrentThreadId();
    LeaveCriticalSection(&pThis->tListenerLock);

    Listener_1407ACB90* pListener = pThis->pListener;
    if (pListener && pThis->nSocket >= 0)
    {
        LeaveCriticalSection(&pThis->tLock);
        pListener->OnClosed(pThis, pThis->aAddress);
        EnterCriticalSection(&pThis->tLock);
    }
    pThis->nSocket = -1;

    EnterCriticalSection(&pThis->tListenerLock);
    Listener_1407ACB90* pPending = pThis->pPendingListener;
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
