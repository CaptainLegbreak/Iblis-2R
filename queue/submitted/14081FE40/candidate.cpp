// Source by chat 2r-s48u (claude-cloud-l2), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct ConnectionSet_140822BE0;
struct Network_1407C0350
{
    char unk0x00[0x10];
    ConnectionSet_140822BE0* pClient;       // 0x10
};
static Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290
static unsigned long long g_0000000141D0B570;   // 0x0000000141D0B570

struct Connection_140822BE0
{
    char aPad000[0x10];
    int nKind;                              // 0x10
    char aPad014[4];
    long long nSocket;                      // 0x18
    long volatile nState;                   // 0x20
    char aPad024[0x248 - 0x24];
    char aLock[0x28];                       // 0x248
};

void sub_0000000140822BE0_RemoveConnection(ConnectionSet_140822BE0* pThis, Connection_140822BE0* pConnection);   // 0x0000000140822BE0
void sub_000000014081D3F0(Connection_140822BE0* p, long long socket);   // 0x000000014081D3F0
// iblis: differs takes the connection, whose socket it closes

// Closes the connection under its lock when its socket is open and it is in the state its kind closes from (kind 0:
// state 4, kind 1: state 6, other kinds: any): removes it from the client's set, closes the socket, marks it closed
// (state 7) and wakes the network thread with one byte on its wake socket.
// 0x000000014081FE40
void sub_000000014081FE40(Connection_140822BE0* pConnection)
{
    EnterCriticalSection(pConnection->aLock);
    if (pConnection->nSocket >= 0)
    {
        int nState = pConnection->nState;
        int nKind = pConnection->nKind;
        if (!(nKind == 0 && nState != 4) && !(nKind == 1 && nState != 6))
        {
            sub_0000000140822BE0_RemoveConnection(g_0000000141DEA290->pClient, pConnection);
            sub_000000014081D3F0(pConnection, pConnection->nSocket);
            pConnection->nSocket = -1;
            _InterlockedExchange(&pConnection->nState, 7);
            if (g_0000000141DEA290->pClient)
            {
                char nWake = 1;
                send(g_0000000141D0B570, &nWake, 1, 0);
            }
        }
    }
    LeaveCriticalSection(pConnection->aLock);
}
