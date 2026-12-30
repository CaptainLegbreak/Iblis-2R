#include <atomic>
struct CRITICAL_SECTION_1407ACB90
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1407ACB90* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1407ACB90* pCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" __declspec(dllimport) int __stdcall getsockopt(unsigned long long nSocket, int nLevel, int nOption, char* pValue, int* pLength);
extern "C" __declspec(dllimport) int __stdcall getpeername(unsigned long long nSocket, void* pName, int* pLength);
extern "C" __declspec(dllimport) int __stdcall getsockname(unsigned long long nSocket, void* pName, int* pLength);

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedExchange)

struct Connection_1407ACB90;
struct Listener_1407ACB90
{
    virtual void Slot0();
    virtual void OnConnected(Connection_1407ACB90* pConnection, int nError, void* pAddress);
    virtual void OnConnectFailed(Connection_1407ACB90* pConnection, void* pAddress);
    virtual void OnClosed(Connection_1407ACB90* pConnection, void* pAddress);
};

struct Connection_1407ACB90
{
    virtual void Slot0();
    virtual void Release();

    std::atomic<int> nRefCount;                 // 0x08
    char unk0x0C[0x18 - 0x0C];
    long long nSocket;                          // 0x18
    std::atomic<int> nState;                    // 0x20
    char unk0x24[0x30 - 0x24];
    Listener_1407ACB90* pListener;              // 0x30
    char unk0x38[0x80 - 0x38];
    char aAddress[0x20];                        // 0x80
    char aLocalAddress[0x20];                   // 0xA0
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

// static (non-original): link-time code generation knew that no pointer reaches these globals. The setters at the end of
// the file only keep the compiler from taking them for constants.
static Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088
extern unsigned long long g_0000000141C1C330;   // 0x0000000141C1C330
void sub_00000001407B1AC0(ConnectionSet_1407B1AC0* pThis, Connection_1407B1AC0* pConnection);   // 0x00000001407B1AC0
struct Object_1407AC2D0;
void sub_00000001407AC2D0(Object_1407AC2D0* pThis, long long nSocket);   // 0x00000001407AC2D0

#define SOL_SOCKET 0xFFFF
#define SO_ERROR 0x1007

__forceinline void SetState(Connection_1407ACB90* pThis, long nState)
{
    pThis->nState = (int)nState;
    if (g_0000000141CFB088->pClient)
    {
        const char nWake = 1;
        send(g_0000000141C1C330, &nWake, 1, 0);
    }
}

// Marks the listener as being called on this thread, so that a new one waits until the call returns.
__forceinline Listener_1407ACB90* BeginListenerCall(Connection_1407ACB90* pThis)
{
    pThis->nRefCount.fetch_add(1);
    EnterCriticalSection(&pThis->tListenerLock);
    ++pThis->nListenerDepth;
    pThis->nListenerThread = GetCurrentThreadId();
    LeaveCriticalSection(&pThis->tListenerLock);
    return pThis->pListener;
}

__forceinline void EndListenerCall(Connection_1407ACB90* const& pThis)
{
    EnterCriticalSection(&pThis->tListenerLock);
    Listener_1407ACB90* pPending = pThis->pPendingListener;
    --pThis->nListenerDepth;
    if (pPending)
    {
        pThis->pListener = pPending;
        pThis->pPendingListener = 0;
    }
    LeaveCriticalSection(&pThis->tListenerLock);
    if (pThis->nRefCount.fetch_sub(1) - 1 == 0)
        pThis->Release();
}

// Finishes a connection attempt, called with the connection's lock held: on an error the socket is closed, otherwise
// both addresses are read; the listener is told either way, outside the lock.
// 0x00000001407AD4D0
void sub_00000001407AD4D0(Connection_1407ACB90* pThis)
{
    int nError;
    int nLength = sizeof(nError);
    if (getsockopt(pThis->nSocket, SOL_SOCKET, SO_ERROR, (char*)&nError, &nLength) != 0)
        return;
    if (nError != 0)
    {
        sub_00000001407B1AC0((ConnectionSet_1407B1AC0*)g_0000000141CFB088->pClient, (Connection_1407B1AC0*)pThis);
        sub_00000001407AC2D0((Object_1407AC2D0*)pThis, pThis->nSocket);
        pThis->nSocket = -1;
        SetState(pThis, 7);
        Listener_1407ACB90* pListener = BeginListenerCall(pThis);
        LeaveCriticalSection(&pThis->tLock);
        if (pListener)
            pListener->OnConnectFailed(pThis, pThis->aAddress);
    }
    else
    {
        SetState(pThis, 6);
        Listener_1407ACB90* pListener = BeginListenerCall(pThis);
        LeaveCriticalSection(&pThis->tLock);
        int nAddress = sizeof(pThis->aAddress);
        getpeername(pThis->nSocket, pThis->aAddress, &nAddress);
        nAddress = sizeof(pThis->aLocalAddress);
        getsockname(pThis->nSocket, pThis->aLocalAddress, &nAddress);
        if (pListener)
            pListener->OnConnected(pThis, 0, pThis->aAddress);
    }
    EnterCriticalSection(&pThis->tLock);
    EndListenerCall(pThis);
}

void SetOnly_g_0000000141CFB088(Network_14074FB60* value) { g_0000000141CFB088 = value; }

