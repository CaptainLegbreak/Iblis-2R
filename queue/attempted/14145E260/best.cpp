// iblis: std:c++17
#include <intrin.h>
#include <new>
#include <atomic>
#include <iso646.h>
#include <string.h>
#include "D2R/Allocator.h"

// A shared object's reference counts.
struct __declspec(novtable) RefCount_14145E260
{
    RefCount_14145E260() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const int nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();
int sub_000000014144F570();   // 0x000000014144F570
struct Table_14146F460;
unsigned long long sub_000000014146F460(Table_14146F460* p);   // 0x000000014146F460

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1400357E0() : pData(aBuffer), nLength(0), nCapacity(0x800000000000000Full) { *pData = 0; }
};
extern const char g_0000000141734440[];   // 0x0000000141734440
// The message that says a process has ended.
struct ProcessEnd_14145E260
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned int nProcess;                  // 0x38
    int nExitCode;                          // 0x3C

    ProcessEnd_14145E260() : pVtbl(g_0000000141734440)
    {
        nCachedSize = 0;
        nProcess = 0;
        nExitCode = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void set_process(unsigned int n) { aHasBits[0] |= 1; nProcess = n; }
    void set_exit_code(int n) { aHasBits[0] |= 2; nExitCode = n; }
};
struct Block_14145E260 : RefCount_14145E260   // vtable 0x0000000141645AF8
{
    __forceinline Block_14145E260() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    ProcessEnd_14145E260 tMessage;                  // 0x10
};
struct SharedMessage_14145E260
{
    ProcessEnd_14145E260* pObject;                  // 0x00
    RefCount_14145E260* pRep;                       // 0x08

    SharedMessage_14145E260(ProcessEnd_14145E260* p, RefCount_14145E260* r) : pObject(p), pRep(r) {}
    ~SharedMessage_14145E260()
    {
        if (pRep)
            pRep->Release();
    }
    ProcessEnd_14145E260* operator->() const { return pObject; }
    ProcessEnd_14145E260& operator*() const { return *pObject; }
};
__forceinline SharedMessage_14145E260 MakeMessage()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_14145E260), 16);
    Block_14145E260* const pBlock = pMemory ? new (pMemory) Block_14145E260() : nullptr;
    return SharedMessage_14145E260(&pBlock->tMessage, pBlock);
}
inline SharedMessage_14145E260 MakeProcessEnd(int nExitCode)
{
    SharedMessage_14145E260 tMessage = MakeMessage();
    tMessage->set_process(GetCurrentProcessId());
    tMessage->set_exit_code(nExitCode);
    return tMessage;
}
struct IPart_14145E260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};
struct Queue_14145E260
{
    char pad00[0x10];
    std::atomic<unsigned long long> nWaiting;            // 0x10
    unsigned long long nSent;               // 0x18
    unsigned long long Size() const { return nWaiting; }
};
struct Flags_14145E260
{
    char pad00[0x10];
    bool bStopped;                          // 0x10
};
inline unsigned long long Waiting(Queue_14145E260* p) { const unsigned long long n = p->nWaiting; return n; }
inline void Log(unsigned long long) {}
inline void LogR(const unsigned long long&) {}
inline bool Empty(const unsigned long long a, const unsigned long long b) { return a == 0 and b == 0; }
struct Counts { unsigned long long a, b; };
inline bool Empty1(const unsigned long long a) { return a == 0; }
inline bool Empty2(const unsigned long long a, const Queue_14145E260& q) { return a == 0 and q.nSent == 0; }
inline bool Empty3(const unsigned long long& a, const unsigned long long& b) { return a == 0 and b == 0; }
inline bool Has(const unsigned long long n) { return n > 0; }
inline bool Has2(const Queue_14145E260* p, const Queue_14145E260* q) { const unsigned long long n = p->nWaiting; if (n) return true; return q->nSent != 0; }
struct ScopedLock_14145E260
{
    CRITICAL_SECTION* pLock;
    explicit ScopedLock_14145E260(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(p); }
    ~ScopedLock_14145E260() { LeaveCriticalSection(pLock); }
};
struct Client_14145E260
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Send(const ProcessEnd_14145E260& tMessage);   // +0x50

    char pad08[0x20];
    CRITICAL_SECTION tLock;                 // 0x28
    Queue_14145E260* pQueue;                        // 0x50
    char pad58[8];
    Queue_14145E260* pRetries;                      // 0x60
    char pad68[0x28];
    IPart_14145E260* pWorker;                       // 0x90
    char pad98[8];
    IPart_14145E260* pTimer;                        // 0xA0
    char padA8[0x28];
    Flags_14145E260* pFlags;                        // 0xD0
    char padD8[0x18];
    IPart_14145E260* pSender;                       // 0xF0

    void sub_000000014145E260(bool bNotify, int nExitCode);
};

// Stops the client: sends the process's last message if asked to, stops the parts and counts what was not sent.
// 0x000000014145E260
void Client_14145E260::sub_000000014145E260(bool bNotify, int nExitCode)
{
    ScopedLock_14145E260 tGuard(&tLock);
    if (bNotify)
    {
        Send(*MakeProcessEnd(nExitCode));
        pSender->Slot1();
    }
    pWorker->Slot6();
    pTimer->Slot1();
    const unsigned long long nWaiting = pQueue->nWaiting;
    if (not Empty(nWaiting, pRetries->nSent))
    {
        if (nWaiting != 0)
        {
            if (sub_000000014144F570())
                sub_000000014144F570();
        }
        if (sub_000000014146F460(reinterpret_cast<Table_14146F460*>(pRetries)))
        {
            if (sub_000000014144F570())
                sub_000000014144F570();
        }
    }
    pFlags->bStopped = true;
    
}
