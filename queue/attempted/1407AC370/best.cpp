// argument 5 of sub_00000001407AC910 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// 0x00000001407AC370  a connection over an accepted socket: empty queues, two locks, the peer and local addresses
// read from the socket, and state 6 (connected)
#include <intrin.h>
typedef unsigned long long SOCKET;
struct sockaddr;
struct CRITICAL_SECTION_1407AC370 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION_1407AC370* pSection);
extern "C" __declspec(dllimport) int __stdcall getpeername(SOCKET s, sockaddr* pName, int* pLength);
extern "C" __declspec(dllimport) int __stdcall getsockname(SOCKET s, sockaddr* pName, int* pLength);

extern const char g_000000014166B600[]; // 0x000000014166B600

struct Lock_1407AC370
{
    CRITICAL_SECTION_1407AC370 tSection;
    Lock_1407AC370() { InitializeCriticalSection(&tSection); }
};

struct List_1407AC370
{
    List_1407AC370* pNext;
    List_1407AC370* pPrev;
    List_1407AC370() { pPrev = this; pNext = this; }
};

struct Buffer_1407AC370
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};

struct Object_1407AC370
{
    const void* pVtbl;                      // 0x000
    Object_1407AC370() { pVtbl = g_000000014166B600; }
};

struct Queue_1407ABE00
{
    char aData[0x138];
    Queue_1407ABE00();   // 0x00000001407ABE00
};

struct Pending_1407AC370
{
    void* p00;     // 0x2B0
    void* p08;     // 0x2B8
    void* p10;     // 0x2C0
    Pending_1407AC370() { p00 = nullptr; p10 = nullptr; p08 = nullptr; }
};

struct Address_1407AC370
{
    char aData[0x20];
};

struct Connection_1407AC370 : Object_1407AC370
{
    int nError = 0;                         // 0x008
    char _unk0x00C[0xC];
    SOCKET hSocket;                         // 0x018
    long volatile nState;                   // 0x020
    char _unk0x024[0x14];
    Buffer_1407AC370 tSend = {};            // 0x038
    char _unk0x050[0x10];
    Buffer_1407AC370 tReceive = {};         // 0x060
    char _unk0x078[0x8];
    Address_1407AC370 tPeer;                // 0x080
    Address_1407AC370 tLocal;               // 0x0A0
    Lock_1407AC370 tLock;                   // 0x0C0
    char _unk0x0E8[0x18];
    List_1407AC370 tList;                   // 0x100
    Queue_1407ABE00 tQueue;                 // 0x110
    Lock_1407AC370 tQueueLock;              // 0x248
    char _unk0x270[0x40];
    Pending_1407AC370 tPending;             // 0x2B0

    Connection_1407AC370(SOCKET hSocket, void* pFirst, void* pSecond);
};

void sub_00000001407AC910(Connection_1407AC370* pConnection, int nMode, void* pFirst, void* pSecond, int nDropped); // 0x00000001407AC910

// 0x00000001407AC370
Connection_1407AC370::Connection_1407AC370(SOCKET hNewSocket, void* pFirst, void* pSecond)
{
    sub_00000001407AC910(this, 0, pFirst, pSecond, 0);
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
