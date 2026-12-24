#include <atomic>
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned long long nSocket, long nCommand, unsigned long* pArgument);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Value_1407AB440
{
    unsigned long long aWords[2];
    unsigned long long nTag;
};
struct Policy
{
    char aGap[0x10];
    unsigned type;
};
struct ConnectionSet_1407B1AC0;
struct Network_14074FB60
{
    char unk0x00[0x10];
    ConnectionSet_1407B1AC0* pClient;       // 0x10
};
extern Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088
extern unsigned long long g_0000000141C1C330;   // 0x0000000141C1C330

struct Connection_1407AEBF0
{
    char unk0x00[0x10];
    int nKind;                              // 0x10
    char unk0x14[4];
    long long nSocket;                      // 0x18
    std::atomic<int> nState;                // 0x20
    char unk0x24[0x38 - 0x24];
    Value_1407AB440 tAddress;               // 0x38
    unsigned short nPort;                   // 0x50
};

unsigned long long sub_00000001407AC220(const Policy* self, int family);   // 0x00000001407AC220
// iblis: differs called on the connection, whose kind is the socket type
Value_1407AB440* sub_00000001407AB440(Value_1407AB440* p, const Value_1407AB440* q);   // 0x00000001407AB440
int sub_00000001407AADE0(long long nSocket, int nKind, unsigned short nPort, unsigned short nFlags, Value_1407AB440* pAddress);   // 0x00000001407AADE0
void sub_00000001407B1AC0(ConnectionSet_1407B1AC0* pThis, Connection_1407AEBF0* pConnection);   // 0x00000001407B1AC0
// iblis: differs connection type
void sub_00000001407AC2D0(Connection_1407AEBF0* p, long long socket);   // 0x00000001407AC2D0
// iblis: differs connection type
void sub_00000001407B15B0(ConnectionSet_1407B1AC0* pNetwork, Connection_1407AEBF0* pConnection);   // 0x00000001407B15B0
// iblis: differs set and connection types

inline long ConnectingState(int nKind)
{
    if (nKind == 1)
        return 6;
    return 4;
}

// Opens the connection's socket if it has none and starts a non-blocking connect to the given address and port:
// on failure unregisters and closes the socket and returns false; on success registers the connection, marks it
// connecting (state 6 for kind 1, else 4) and wakes the network thread with one byte on its wake socket.
// 0x00000001407AEBF0
bool sub_00000001407AEBF0(Connection_1407AEBF0* pConnection, unsigned short nPort, unsigned short nFlags, const Value_1407AB440* pAddress)
{
    if (pConnection->nSocket < 0)
    {
        pConnection->nSocket = sub_00000001407AC220((const Policy*)pConnection, ((const int*)pAddress)[4]);
        if (pConnection->nSocket >= 0)
        {
            sub_00000001407AB440(&pConnection->tAddress, pAddress);
            pConnection->nPort = nPort;
            if (sub_00000001407AADE0(pConnection->nSocket, pConnection->nKind, nPort, nFlags, &pConnection->tAddress))
            {
                pConnection->nPort = 0;
                sub_00000001407B1AC0(g_0000000141CFB088->pClient, pConnection);
                sub_00000001407AC2D0(pConnection, pConnection->nSocket);
                pConnection->nSocket = -1;
                return false;
            }
            unsigned long nArgument = 1;
            ioctlsocket(pConnection->nSocket, 0x8004667E, &nArgument);
            sub_00000001407B15B0(g_0000000141CFB088->pClient, pConnection);
            pConnection->nState.store(pConnection->nKind == 1 ? 6 : 4);
            if (g_0000000141CFB088->pClient)
            {
                *(char*)&nArgument = 1;
                send(g_0000000141C1C330, (const char*)&nArgument, 1, 0);
            }
            return true;
        }
    }
    return false;
}
