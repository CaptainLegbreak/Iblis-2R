#include <atomic>
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned long long nSocket, long nCommand, unsigned long* pArgument);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Value_14081C560
{
    unsigned long long aWords[2];
    unsigned long long nTag;
};
struct Policy
{
    char aGap[0x10];
    unsigned type;
};
struct ConnectionSet_140822BE0;
struct Network_1407C0350
{
    char unk0x00[0x10];
    ConnectionSet_140822BE0* pClient;       // 0x10
};
extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290
extern unsigned long long g_0000000141D0B570;   // 0x0000000141D0B570

struct Connection_14081FD10
{
    char unk0x00[0x10];
    int nKind;                              // 0x10
    char unk0x14[4];
    long long nSocket;                      // 0x18
    std::atomic<int> nState;                // 0x20
    char unk0x24[0x38 - 0x24];
    Value_14081C560 tAddress;               // 0x38
    unsigned short nPort;                   // 0x50
};

unsigned long long sub_000000014081D340(const Policy* self, int family);   // 0x000000014081D340
// iblis: differs called on the connection, whose kind is the socket type
Value_14081C560* sub_000000014081C560(Value_14081C560* p, const Value_14081C560* q);   // 0x000000014081C560
int sub_000000014081BF00(long long nSocket, int nKind, unsigned short nPort, unsigned short nFlags, Value_14081C560* pAddress);   // 0x000000014081BF00
void sub_0000000140822BE0(ConnectionSet_140822BE0* pThis, Connection_14081FD10* pConnection);   // 0x0000000140822BE0
// iblis: differs connection type
void sub_000000014081D3F0(Connection_14081FD10* p, long long socket);   // 0x000000014081D3F0
// iblis: differs connection type
void sub_00000001408226D0(ConnectionSet_140822BE0* pNetwork, Connection_14081FD10* pConnection);   // 0x00000001408226D0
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
// 0x000000014081FD10
bool sub_000000014081FD10(Connection_14081FD10* pConnection, unsigned short nPort, unsigned short nFlags, const Value_14081C560* pAddress)
{
    if (pConnection->nSocket < 0)
    {
        pConnection->nSocket = sub_000000014081D340((const Policy*)pConnection, ((const int*)pAddress)[4]);
        if (pConnection->nSocket >= 0)
        {
            sub_000000014081C560(&pConnection->tAddress, pAddress);
            pConnection->nPort = nPort;
            if (sub_000000014081BF00(pConnection->nSocket, pConnection->nKind, nPort, nFlags, &pConnection->tAddress))
            {
                pConnection->nPort = 0;
                sub_0000000140822BE0(g_0000000141DEA290->pClient, pConnection);
                sub_000000014081D3F0(pConnection, pConnection->nSocket);
                pConnection->nSocket = -1;
                return false;
            }
            unsigned long nArgument = 1;
            ioctlsocket(pConnection->nSocket, 0x8004667E, &nArgument);
            sub_00000001408226D0(g_0000000141DEA290->pClient, pConnection);
            pConnection->nState.store(pConnection->nKind == 1 ? 6 : 4);
            if (g_0000000141DEA290->pClient)
            {
                *(char*)&nArgument = 1;
                send(g_0000000141D0B570, (const char*)&nArgument, 1, 0);
            }
            return true;
        }
    }
    return false;
}
