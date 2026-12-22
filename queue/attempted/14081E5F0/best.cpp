#include <atomic>
struct CRITICAL_SECTION_14081DCB0
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14081DCB0* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14081DCB0* pCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" __declspec(dllimport) int __stdcall getsockopt(unsigned long long nSocket, int nLevel, int nOption, char* pValue, int* pLength);
extern "C" __declspec(dllimport) int __stdcall getpeername(unsigned long long nSocket, void* pName, int* pLength);
extern "C" __declspec(dllimport) int __stdcall getsockname(unsigned long long nSocket, void* pName, int* pLength);

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedExchange)

struct Connection_14081DCB0;
struct Listener_14081DCB0
{
    virtual void Slot0();
    virtual void OnConnected(Connection_14081DCB0* pConnection, int nError, void* pAddress);
    virtual void OnConnectFailed(Connection_14081DCB0* pConnection, void* pAddress);
    virtual void OnClosed(Connection_14081DCB0* pConnection, void* pAddress);
};

struct Connection_14081DCB0
{
    virtual void Slot0();
    virtual void Release();

    std::atomic<int> nRefCount;                 // 0x08
    char unk0x0C[0x18 - 0x0C];
    long long nSocket;                          // 0x18
    std::atomic<int> nState;                    // 0x20
    char unk0x24[0x30 - 0x24];
    Listener_14081DCB0* pListener;              // 0x30
    char unk0x38[0x80 - 0x38];
    char aAddress[0x20];                        // 0x80
    char aLocalAddress[0x20];                   // 0xA0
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

#define SOL_SOCKET 0xFFFF
#define SO_ERROR 0x1007

__forceinline void SetState(Connection_14081DCB0* pThis, long nState)
{
    pThis->nState = (int)nState;
    if (g_0000000141DEA290->pClient)
    {
        const char nWake = 1;
        send(g_0000000141D0B570, &nWake, 1, 0);
    }
}

// Marks the listener as being called on this thread, so that a new one waits until the call returns.
__forceinline Listener_14081DCB0* BeginListenerCall(Connection_14081DCB0* pThis)
{
    pThis->nRefCount.fetch_add(1);
    EnterCriticalSection(&pThis->tListenerLock);
    ++pThis->nListenerDepth;
    pThis->nListenerThread = GetCurrentThreadId();
    LeaveCriticalSection(&pThis->tListenerLock);
    return pThis->pListener;
}

__forceinline void EndListenerCall(Connection_14081DCB0* pThis)
{
    EnterCriticalSection(&pThis->tListenerLock);
    Listener_14081DCB0* pPending = pThis->pPendingListener;
    --pThis->nListenerDepth;
    if (pPending)
    {
        pThis->pListener = pPending;
        pThis->pPendingListener = 0;
    }
    LeaveCriticalSection(&pThis->tListenerLock);
    if (--pThis->nRefCount == 0)
        pThis->Release();
}

// Finishes a connection attempt, called with the connection's lock held: on an error the socket is closed, otherwise
// both addresses are read; the listener is told either way, outside the lock.
// 0x000000014081E5F0
void sub_000000014081E5F0(Connection_14081DCB0* pThis)
{
    int nError;
    int nLength = sizeof(nError);
    if (getsockopt(pThis->nSocket, SOL_SOCKET, SO_ERROR, (char*)&nError, &nLength) != 0)
        return;
    if (nError != 0)
    {
        sub_0000000140822BE0((ConnectionSet_140822BE0*)g_0000000141DEA290->pClient, (Connection_140822BE0*)pThis);
        sub_000000014081D3F0((Object_14081D3F0*)pThis, pThis->nSocket);
        pThis->nSocket = -1;
        SetState(pThis, 7);
        Listener_14081DCB0* pListener = BeginListenerCall(pThis);
        LeaveCriticalSection(&pThis->tLock);
        if (pListener)
            pListener->OnConnectFailed(pThis, pThis->aAddress);
    }
    else
    {
        SetState(pThis, 6);
        Listener_14081DCB0* pListener = BeginListenerCall(pThis);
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
