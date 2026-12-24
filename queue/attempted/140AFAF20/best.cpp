// Shuts down an I/O completion worker: cancels every pending request it tracks, stops and closes its thread and
// port, frees the request table, waits for in-flight callbacks to drain, then hands itself back to its owner.
struct IAllocator_140AB9950;
struct Table_140AB9950
{
    int* pIndex;                    // +0x00
    void* pEntries;                 // +0x08
    void* pKeys;                    // +0x10
    IAllocator_140AB9950* pAlloc;   // +0x18
    unsigned nIndexCount;           // +0x20
    unsigned nUsed;                 // +0x24
};

void sub_0000000140AB9950(Table_140AB9950* pTable);   // 0x0000000140AB9950

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void** pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void** pLock);
extern "C" __declspec(dllimport) int __stdcall CancelIoEx(void* hFile, void* pOverlapped);
extern "C" __declspec(dllimport) int __stdcall PostQueuedCompletionStatus(void* hPort, unsigned long nBytes, unsigned long long nKey, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

struct Request_140AFAF20
{
    char pad00[0x20];
    void* hFile;                    // 0x20
};

struct Entry_140AFAF20
{
    void* pKey;                     // 0x00
    Request_140AFAF20* pRequest;    // 0x08
};

struct Thread_140AFAF20
{
    void* hHandle;

    void Join()
    {
        WaitForSingleObject(hHandle, 0xFFFFFFFF);
        CloseHandle(hHandle);
        hHandle = nullptr;
    }
};

struct Worker_140AFAF20;
struct IOwner_140AFAF20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(Worker_140AFAF20* pWorker);
};

struct Worker_140AFAF20
{
    IOwner_140AFAF20* pOwner;       // 0x00
    char pad08[0x8];
    void* hPort;                    // 0x10
    Thread_140AFAF20 tThread;       // 0x18
    void* volatile pBusy;           // 0x20
    char pad28[0x8];
    char volatile bStop;            // 0x30
    char pad31[0x7];
    void* pLock;                    // 0x38
    Table_140AB9950 tRequests;      // 0x40
};

// 0x0000000140AFAF20
void sub_0000000140AFAF20(Worker_140AFAF20* pWorker)
{
    if (!pWorker)
        return;
    IOwner_140AFAF20* pOwner = pWorker->pOwner;
    AcquireSRWLockExclusive(&pWorker->pLock);
    Entry_140AFAF20* pEntry = (Entry_140AFAF20*)pWorker->tRequests.pEntries;
    Entry_140AFAF20* pEnd = pEntry + pWorker->tRequests.nUsed;
    for (; pEntry != pEnd; ++pEntry)
    {
        Request_140AFAF20* pRequest = pEntry->pRequest;
        CancelIoEx(pRequest->hFile, pRequest);
    }
    ReleaseSRWLockExclusive(&pWorker->pLock);
    if (pWorker->hPort != (void*)-1)
    {
        _InterlockedExchange8(&pWorker->bStop, 1);
        PostQueuedCompletionStatus(pWorker->hPort, 0, 2, nullptr);
        Thread_140AFAF20* pThread = &pWorker->tThread;
        pThread->Join();
        CloseHandle(pWorker->hPort);
    }
    sub_0000000140AB9950(&pWorker->tRequests);
    while (pWorker->pBusy)
        _mm_pause();
    pOwner->Release(pWorker);
}
