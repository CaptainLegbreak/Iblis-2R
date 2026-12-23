// argument 5 of sub_000000014081DA30 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// 0x000000014081D490  a connection over an accepted socket: empty queues, two locks, the peer and local addresses
// read from the socket, and state 6 (connected)
#include <intrin.h>
typedef unsigned long long SOCKET;
struct sockaddr;
struct CRITICAL_SECTION_14081D490 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION_14081D490* pSection);
extern "C" __declspec(dllimport) int __stdcall getpeername(SOCKET s, sockaddr* pName, int* pLength);
extern "C" __declspec(dllimport) int __stdcall getsockname(SOCKET s, sockaddr* pName, int* pLength);

extern const char g_0000000141758760[]; // 0x0000000141758760

struct Lock_14081D490
{
    CRITICAL_SECTION_14081D490 tSection;
    Lock_14081D490() { InitializeCriticalSection(&tSection); }
};

struct List_14081D490
{
    List_14081D490* pNext;
    List_14081D490* pPrev;
    List_14081D490() { pPrev = this; pNext = this; }
};

struct Buffer_14081D490
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};

struct Object_14081D490
{
    const void* pVtbl;                      // 0x000
    Object_14081D490() { pVtbl = g_0000000141758760; }
};

struct Queue_14081CF20
{
    char aData[0x138];
    Queue_14081CF20();   // 0x000000014081CF20
};

struct Pending_14081D490
{
    void* p00;     // 0x2B0
    void* p08;     // 0x2B8
    void* p10;     // 0x2C0
    Pending_14081D490() { p00 = nullptr; p10 = nullptr; p08 = nullptr; }
};

struct Address_14081D490
{
    char aData[0x20];
};

struct Connection_14081D490 : Object_14081D490
{
    int nError = 0;                         // 0x008
    char _unk0x00C[0xC];
    SOCKET hSocket;                         // 0x018
    long volatile nState;                   // 0x020
    char _unk0x024[0x14];
    Buffer_14081D490 tSend = {};            // 0x038
    char _unk0x050[0x10];
    Buffer_14081D490 tReceive = {};         // 0x060
    char _unk0x078[0x8];
    Address_14081D490 tPeer;                // 0x080
    Address_14081D490 tLocal;               // 0x0A0
    Lock_14081D490 tLock;                   // 0x0C0
    char _unk0x0E8[0x18];
    List_14081D490 tList;                   // 0x100
    Queue_14081CF20 tQueue;                 // 0x110
    Lock_14081D490 tQueueLock;              // 0x248
    char _unk0x270[0x40];
    Pending_14081D490 tPending;             // 0x2B0

    Connection_14081D490(SOCKET hSocket, void* pFirst, void* pSecond);
};

void sub_000000014081DA30(Connection_14081D490* pConnection, int nMode, void* pFirst, void* pSecond, int nDropped); // 0x000000014081DA30

// 0x000000014081D490
Connection_14081D490::Connection_14081D490(SOCKET hNewSocket, void* pFirst, void* pSecond)
{
    sub_000000014081DA30(this, 0, pFirst, pSecond, 0);
    {
        int nLength = 0x20;
        getpeername(hNewSocket, reinterpret_cast<sockaddr*>(&tPeer), &nLength);
    }
    {
        int nLength = 0x20;
        getsockname(hNewSocket, reinterpret_cast<sockaddr*>(&tLocal), &nLength);
    }
    hSocket = hNewSocket;
    _InterlockedExchange(&nState, 6);
}
