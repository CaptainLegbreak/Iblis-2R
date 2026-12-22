
## 2r-8hy5 (claude), 2026-12-22 09:07:32Z

# 14081D490: connection constructor over an accepted socket

Best: 8 bytes differ, all from the frame size (work/14081D490/candidate.cpp).
- A base that stores the vtable (g_141758760) first; buffers at 0x38/0x60 as `= {}` aggregates (xorps + movups +
  qword); locks at 0xC0/0x248 are InitializeCriticalSection members; list head at 0x100 sets prev then next;
  member at 0x110 is built by sub_14081CF20; the three pointers at 0x2B0 are cleared in the order 0x2B0, 0x2C0, 0x2B8
  (a ctor body, not member initializers).
- Body: sub_14081DA30(this, 0, a3, a4); then getpeername (import slot 0x1415DD0E8: socket, this+0x80, &len 0x20) and
  getsockname (this+0xA0), each with its own scoped `int nLength = 0x20` so both share rcx's home slot; then socket
  at +0x18 and _InterlockedExchange(state +0x20, 6).

Still different: the original's frame is sub rsp,0x30, ours 0x20, with no stack-argument store anywhere. Per
MATCHING_LESSONS ("Dropped stack arguments"), that looks like a fifth argument of a callee (probably
sub_14081DA30, still open) that LTCG dropped; it would need an entry in build/ltcg_dropped_args.json, which is the
owner's to add.

## 2r-5fe7 (claude), 2026-12-22 11:59:15Z

# 0x14081D490

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x000000014081DA30, argument 4 (counted from 0, [rsp+0x20]).
Evidence: its two call sites (0x14081D490, 0x14081D6F0) store nothing there and both keep the slot in a 0x30 frame; the callee never touches it.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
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
    sub_000000014081DA30(this, 0, pFirst, pSecond, 1);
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
```
