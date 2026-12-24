// Source by chat 2r-s48u (claude-cloud-l2), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct ConnectionSet_1407B1AC0;
struct Network_14074FB60
{
    char unk0x00[0x10];
    ConnectionSet_1407B1AC0* pClient;       // 0x10
};
static Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088
static unsigned long long g_0000000141C1C330;   // 0x0000000141C1C330

struct Connection_1407B1AC0
{
    char aPad000[0x10];
    int nKind;                              // 0x10
    char aPad014[4];
    long long nSocket;                      // 0x18
    long volatile nState;                   // 0x20
    char aPad024[0x248 - 0x24];
    char aLock[0x28];                       // 0x248
};

void sub_00000001407B1AC0_RemoveConnection(ConnectionSet_1407B1AC0* pThis, Connection_1407B1AC0* pConnection);   // 0x00000001407B1AC0
void sub_00000001407AC2D0(Connection_1407B1AC0* p, long long socket);   // 0x00000001407AC2D0
// iblis: differs takes the connection, whose socket it closes

// Closes the connection under its lock when its socket is open and it is in the state its kind closes from (kind 0:
// state 4, kind 1: state 6, other kinds: any): removes it from the client's set, closes the socket, marks it closed
// (state 7) and wakes the network thread with one byte on its wake socket.
// 0x00000001407AED20
void sub_00000001407AED20(Connection_1407B1AC0* pConnection)
{
    EnterCriticalSection(pConnection->aLock);
    if (pConnection->nSocket >= 0)
    {
        int nState = pConnection->nState;
        int nKind = pConnection->nKind;
        if (!(nKind == 0 && nState != 4) && !(nKind == 1 && nState != 6))
        {
            sub_00000001407B1AC0_RemoveConnection(g_0000000141CFB088->pClient, pConnection);
            sub_00000001407AC2D0(pConnection, pConnection->nSocket);
            pConnection->nSocket = -1;
            _InterlockedExchange(&pConnection->nState, 7);
            if (g_0000000141CFB088->pClient)
            {
                char nWake = 1;
                send(g_0000000141C1C330, &nWake, 1, 0);
            }
        }
    }
    LeaveCriticalSection(pConnection->aLock);
}
