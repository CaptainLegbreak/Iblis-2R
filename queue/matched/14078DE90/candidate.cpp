// iblis: std:c++17
#include <atomic>

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A counted object. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_14078DE90
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};

struct Worker_14078DE90 : Shared_14078DE90
{
    char a10[0x30];                         // 0x10
    void* hThread;                          // 0x40
    int n48;                                // 0x48
    std::atomic<bool> bRunning;             // 0x4C
    std::atomic<int> bStop;                 // 0x50

    // Waits for the thread to end and closes it; false when it is still running after the time.
    __forceinline bool Join(unsigned long nMilliseconds)
    {
        if (!hThread || !bRunning.load())
            return true;
        if (WaitForSingleObjectEx(hThread, nMilliseconds, 0) != 0)
            return false;
        CloseHandle(hThread);
        hThread = nullptr;
        return true;
    }
};

struct WorkerRef_14078DE90
{
    Worker_14078DE90* pShared;              // 0x00

    __forceinline ~WorkerRef_14078DE90()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Clear()
    {
        Worker_14078DE90* const p = pShared;
        if (p)
        {
            pShared = nullptr;
            p->Release();
        }
    }
};
struct Workers_14078DE90
{
    WorkerRef_14078DE90* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Clear()
    {
        const unsigned int n = nCount;
        if (n != 0)
        {
            WorkerRef_14078DE90* const pEnd = pData + n;
            for (long long i = -(int)n; i < 0; ++i)
                pEnd[i].~WorkerRef_14078DE90();
        }
        nCount = 0;
    }
};

// The number of threads that wait, and what they wait on.
struct Semaphore_14078DE90
{
    std::atomic<int> nWaiting;              // 0x00
    void* hSemaphore;                       // 0x08

    __forceinline void WakeAll()
    {
        int n = nWaiting.load();
        while (n > 0)
        {
            if (nWaiting.compare_exchange_weak(n, 0))
            {
                if (nWaiting.load() >= 0)
                    (void)nWaiting.load();
                ReleaseSemaphore(hSemaphore, n, nullptr);
                return;
            }
        }
    }
};

struct Pool_14078DE90
{
    char a00[0x18];                         // 0x00
    Workers_14078DE90 tWorkers;             // 0x18
    char a28[0x50];                         // 0x28
    Semaphore_14078DE90 tWake;              // 0x78

    void sub_000000014078DE90();
};

// Ends the worker threads: tells them all to stop, wakes them, waits for each and lets it go.
// 0x000000014078DE90
void Pool_14078DE90::sub_000000014078DE90()
{
    if (tWorkers.nCount == 0)
        return;
    for (unsigned int i = 0; i < tWorkers.nCount; ++i)
        tWorkers.pData[i].pShared->bStop.exchange(1);
    tWake.WakeAll();
    for (unsigned int i = 0; i < tWorkers.nCount; ++i)
    {
        Worker_14078DE90* const p = tWorkers.pData[i].pShared;
        if (p)
            p->AddRef();
        if (p->bRunning.load())
        {
            tWake.WakeAll();
            if (!p->Join(100))
                p->Join(0xFFFFFFFF);
        }
        tWorkers.pData[i].Clear();
        p->Release();
    }
    tWorkers.Clear();
}
