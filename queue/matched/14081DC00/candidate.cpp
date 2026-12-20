// Cancels a connection that is still connecting (state 6), under its main lock: a connection of kind 1 is removed
// from the network set and its socket closed (state 7), any other kind is marked state 8; then the socket thread is woken.
struct CRITICAL_SECTION_14081DC00
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14081DC00* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14081DC00* pCriticalSection);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Connection_14081DC00
{
    char unk0x00[0x10];
    int nKind;                                  // 0x10
    char unk0x14[0x18 - 0x14];
    long long nSocket;                          // 0x18
    long volatile nState;                       // 0x20
    char unk0x24[0x248 - 0x24];
    CRITICAL_SECTION_14081DC00 tLock;           // 0x248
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

// 0x000000014081DC00
void sub_000000014081DC00(Connection_14081DC00* pThis)
{
    EnterCriticalSection(&pThis->tLock);
    if (pThis->nSocket >= 0 && pThis->nState == 6)
    {
        if (pThis->nKind == 1)
        {
            sub_0000000140822BE0((ConnectionSet_140822BE0*)g_0000000141DEA290->pClient, (Connection_140822BE0*)pThis);
            sub_000000014081D3F0((Object_14081D3F0*)pThis, pThis->nSocket);
            pThis->nSocket = -1;
            _InterlockedExchange(&pThis->nState, 7);
        }
        else
        {
            _InterlockedExchange(&pThis->nState, 8);
        }
        if (g_0000000141DEA290->pClient)
        {
            const char nWake = 1;
            send(g_0000000141D0B570, &nWake, 1, 0);
        }
    }
    LeaveCriticalSection(&pThis->tLock);
}
