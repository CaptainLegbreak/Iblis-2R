extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

// Spin lock that holds its own address while taken.
struct SpinLock_140B6CEF0
{
    void* volatile pOwner;

    void Lock()
    {
        while (_InterlockedExchangePointer(&pOwner, (void*)&pOwner))
        {
            do
            {
                _mm_pause();
            } while (pOwner);
        }
    }

    void Unlock()
    {
        pOwner = nullptr;
    }
};

struct Worker_140B6CEF0
{
    char unk0x00[0x18];
    void* hThread;                          // 0x18
    char unk0x20[0x80 - 0x20];
    SpinLock_140B6CEF0 tLock;               // 0x80
    void* hSemaphore;                       // 0x88
    bool bRunning;                          // 0x90
    char unk0x91;                           // 0x91
    bool bWaiting;                          // 0x92

    void CloseThread()
    {
        if (hThread != (void*)-1)
        {
            CloseHandle(hThread);
            hThread = (void*)-1;
        }
    }
};

struct WorkerRef_140B6CEF0
{
    Worker_140B6CEF0* pWorker;              // 0x00
    bool bOwned;                            // 0x08

    void Stop();
};

// Closes the worker's thread handle and marks it stopped; wakes it if it is waiting on its semaphore.
// 0x0000000140B6CEF0
void WorkerRef_140B6CEF0::Stop()
{
    if (!bOwned)
        return;
    pWorker->tLock.Lock();
    pWorker->CloseThread();
    pWorker->bRunning = false;
    bool bWake = pWorker->bWaiting;
    pWorker->tLock.Unlock();
    if (bWake)
        ReleaseSemaphore(pWorker->hSemaphore, 1, nullptr);
}
