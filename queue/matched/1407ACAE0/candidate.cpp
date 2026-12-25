// Cancels a connection that is still connecting (state 6), under its main lock: a connection of kind 1 is removed
// from the network set and its socket closed (state 7), any other kind is marked state 8; then the socket thread is woken.
struct CRITICAL_SECTION_1407ACAE0
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1407ACAE0* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1407ACAE0* pCriticalSection);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Connection_1407ACAE0
{
    char unk0x00[0x10];
    int nKind;                                  // 0x10
    char unk0x14[0x18 - 0x14];
    long long nSocket;                          // 0x18
    long volatile nState;                       // 0x20
    char unk0x24[0x248 - 0x24];
    CRITICAL_SECTION_1407ACAE0 tLock;           // 0x248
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

// 0x00000001407ACAE0
void sub_00000001407ACAE0(Connection_1407ACAE0* pThis)
{
    EnterCriticalSection(&pThis->tLock);
    if (pThis->nSocket >= 0 && pThis->nState == 6)
    {
        if (pThis->nKind == 1)
        {
            sub_00000001407B1AC0((ConnectionSet_1407B1AC0*)g_0000000141CFB088->pClient, (Connection_1407B1AC0*)pThis);
            sub_00000001407AC2D0((Object_1407AC2D0*)pThis, pThis->nSocket);
            pThis->nSocket = -1;
            _InterlockedExchange(&pThis->nState, 7);
        }
        else
        {
            _InterlockedExchange(&pThis->nState, 8);
        }
        if (g_0000000141CFB088->pClient)
        {
            const char nWake = 1;
            send(g_0000000141C1C330, &nWake, 1, 0);
        }
    }
    LeaveCriticalSection(&pThis->tLock);
}
