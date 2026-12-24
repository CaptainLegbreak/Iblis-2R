#include <new>
#include <atomic>
extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pSRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pSRWLock);

struct Registry_140ABCD60
{
    void* pUnused;                                                                    // 0x00
    void* (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, const void* pThird, int nValue);                    // 0x08
    void* pContext;                                                                   // 0x10
};
Registry_140ABCD60* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
// iblis: differs its first use as this registry; the accessor returns the shared object
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern const int g_000000014157AA9C;   // 0x000000014157AA9C

struct Element_140AA1BC0 { char unk0x00[0x08]; };
struct IAllocator_140AA1BC0;
struct Array_140AA1BC0
{
    IAllocator_140AA1BC0* pAllocator;       // 0x00
    Element_140AA1BC0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140AA1BC0(Array_140AA1BC0* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0
void sub_0000000140ACA190(void* pTarget, int nValue);   // 0x0000000140ACA190
struct Worker_140AE0390;
void sub_0000000140AE0390(Worker_140AE0390* pWorker);   // 0x0000000140AE0390

// A string with its allocator (tagged with bit 0) and 23 characters of its own; the last byte counts the room left.
struct String_140ACB370;
void sub_0000000140B54620(String_140ACB370* pString, int nPos, const char* pText, unsigned long long nLength);   // 0x0000000140B54620
struct String_140ACB370
{
    unsigned long long nAllocator;          // 0x00
    char aBuffer[0x17];                     // 0x08
    unsigned char nRoom;                    // 0x1F

    __forceinline String_140ACB370(const char* pszText)
    {
        nAllocator = (unsigned long long)sub_0000000140AB5FD0() | 1;
        aBuffer[0] = 0;
        nRoom = 0x17;
        sub_0000000140B54620(this, 0, pszText, strlen(pszText));
    }
};

struct Request_140ACB370
{
    char pad00[0x18];
    int nId;                                // 0x18
};

struct Job_140ACB370
{
    void* pContext;                         // 0x00
    struct Queue_140ACB370* pQueue;         // 0x08
    Request_140ACB370* pRequest;            // 0x10
    int nId;                                // 0x18
    String_140ACB370 tName;                 // 0x20
    int n40;                                // 0x40
    bool b44;                               // 0x44
    void* p48;                              // 0x48
    int nState;                             // 0x50
};

struct Queue_140ACB370
{
    char pad00[8];
    void* pContext;                         // 0x08
    char pad10[8];
    void* tLock;                            // 0x18
    char pad20[0x30];
    Array_140AA1BC0 tJobs;                  // 0x50
    char pad68[0xD8 - 0x68];
    std::atomic<bool> bClosed;              // 0xD8
};

inline bool IsClosed_140ACB370(const Queue_140ACB370* pQueue)
{
    return pQueue->bClosed;
}

// Queues a named job for the request and wakes the worker; a closed queue fails the request at once.
// 0x0000000140ACB370
void sub_0000000140ACB370(Queue_140ACB370* pQueue, const char* pszName, Request_140ACB370* pRequest)
{
    if (IsClosed_140ACB370(pQueue))
    {
        sub_0000000140ACA190(pRequest, g_000000014157AA9C);
        return;
    }
    Registry_140ABCD60* pRegistry = sub_0000000140AB5FD0();
    Job_140ACB370* pJob = (Job_140ACB370*)pRegistry->pfnRegister(pRegistry->pContext, nullptr, (void*)0x58, (void*)8, false, g_0000000141568C30, 0);
    pJob->pContext = pQueue->pContext;
    pJob->pQueue = pQueue;
    pJob->pRequest = pRequest;
    pJob->nId = pRequest->nId;
    new (&pJob->tName) String_140ACB370(pszName);
    pJob->n40 = 0;
    pJob->b44 = false;
    pJob->p48 = nullptr;
    pJob->nState = 2;
    AcquireSRWLockExclusive(&pQueue->tLock);
    if (pQueue->tJobs.nSize == pQueue->tJobs.nCapacity)
        sub_0000000140AA1BC0(&pQueue->tJobs, pQueue->tJobs.nSize + 1);
    ((Job_140ACB370**)pQueue->tJobs.pData)[pQueue->tJobs.nSize] = pJob;
    ++pQueue->tJobs.nSize;
    ReleaseSRWLockExclusive(&pQueue->tLock);
    sub_0000000140AE0390((Worker_140AE0390*)pQueue);
}
