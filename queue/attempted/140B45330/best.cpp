#include <new>
#include <atomic>
extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pSRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pSRWLock);

struct Registry_140B36D20
{
    void* pUnused;                                                                    // 0x00
    void* (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, const void* pThird, int nValue);                    // 0x08
    void* pContext;                                                                   // 0x10
};
Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs its first use as this registry; the accessor returns the shared object
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const int g_000000014165C8CC;   // 0x000000014165C8CC

struct Element_140B1BA90 { char unk0x00[0x08]; };
struct IAllocator_140B1BA90;
struct Array_140B1BA90
{
    IAllocator_140B1BA90* pAllocator;       // 0x00
    Element_140B1BA90* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140B1BA90(Array_140B1BA90* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90
void sub_0000000140B44150(void* pTarget, int nValue);   // 0x0000000140B44150
struct Worker_140B5A2F0;
void sub_0000000140B5A2F0(Worker_140B5A2F0* pWorker);   // 0x0000000140B5A2F0

// A string with its allocator (tagged with bit 0) and 23 characters of its own; the last byte counts the room left.
struct String_140B45330;
void sub_0000000140BCF210(String_140B45330* pString, int nPos, const char* pText, unsigned long long nLength);   // 0x0000000140BCF210
struct String_140B45330
{
    unsigned long long nAllocator;          // 0x00
    char aBuffer[0x17];                     // 0x08
    unsigned char nRoom;                    // 0x1F

    __forceinline String_140B45330(const char* pszText)
    {
        nAllocator = (unsigned long long)sub_0000000140B2F040() | 1;
        aBuffer[0] = 0;
        nRoom = 0x17;
        sub_0000000140BCF210(this, 0, pszText, strlen(pszText));
    }
};

struct Request_140B45330
{
    char pad00[0x18];
    int nId;                                // 0x18
};

struct Job_140B45330
{
    void* pContext;                         // 0x00
    struct Queue_140B45330* pQueue;         // 0x08
    Request_140B45330* pRequest;            // 0x10
    int nId;                                // 0x18
    String_140B45330 tName;                 // 0x20
    int n40;                                // 0x40
    bool b44;                               // 0x44
    void* p48;                              // 0x48
    int nState;                             // 0x50
};

struct Queue_140B45330
{
    char pad00[8];
    void* pContext;                         // 0x08
    char pad10[8];
    void* tLock;                            // 0x18
    char pad20[0x30];
    Array_140B1BA90 tJobs;                  // 0x50
    char pad68[0xD8 - 0x68];
    std::atomic<bool> bClosed;              // 0xD8
};

inline bool IsClosed_140B45330(const Queue_140B45330* pQueue)
{
    return pQueue->bClosed;
}

// Queues a named job for the request and wakes the worker; a closed queue fails the request at once.
// 0x0000000140B45330
void sub_0000000140B45330(Queue_140B45330* pQueue, const char* pszName, Request_140B45330* pRequest)
{
    if (IsClosed_140B45330(pQueue))
    {
        sub_0000000140B44150(pRequest, g_000000014165C8CC);
        return;
    }
    Registry_140B36D20* pRegistry = sub_0000000140B2F040();
    Job_140B45330* pJob = (Job_140B45330*)pRegistry->pfnRegister(pRegistry->pContext, nullptr, (void*)0x58, (void*)8, false, g_00000001415F6C40, 0);
    pJob->pContext = pQueue->pContext;
    pJob->pQueue = pQueue;
    pJob->pRequest = pRequest;
    pJob->nId = pRequest->nId;
    new (&pJob->tName) String_140B45330(pszName);
    pJob->n40 = 0;
    pJob->b44 = false;
    pJob->p48 = nullptr;
    pJob->nState = 2;
    AcquireSRWLockExclusive(&pQueue->tLock);
    if (pQueue->tJobs.nSize == pQueue->tJobs.nCapacity)
        sub_0000000140B1BA90(&pQueue->tJobs, pQueue->tJobs.nSize + 1);
    ((Job_140B45330**)pQueue->tJobs.pData)[pQueue->tJobs.nSize] = pJob;
    ++pQueue->tJobs.nSize;
    ReleaseSRWLockExclusive(&pQueue->tLock);
    sub_0000000140B5A2F0((Worker_140B5A2F0*)pQueue);
}
