extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)

void sub_0000000140B6B170(void* pQueue);   // 0x0000000140B6B170
// iblis: differs the same object under the type this unit uses
int sub_0000000140B6AF60(void* pQueue);    // 0x0000000140B6AF60

struct SpinLock_140B653E0
{
    void* volatile pOwner;

    void Lock()
    {
        while (_InterlockedExchangePointer(&pOwner, (void*)&pOwner))
        {
            do
            {
                _mm_pause();
            }
            while (pOwner);
        }
    }

    void Unlock()
    {
        pOwner = nullptr;
    }
};

struct Worker_140B653E0
{
    char pad00[0x30];
    char tQueue[0x80];                      // 0x30
    SpinLock_140B653E0 tLock;               // 0xB0
    char padB8[0x2D];
    bool bIdle;                             // 0xE5
};

// Flushes the worker's queue under its spin lock, then marks it idle when nothing is left.
// 0x0000000140B653E0
void sub_0000000140B653E0(Worker_140B653E0* pWorker)
{
    auto value = pWorker->tQueue;
    pWorker->tLock.Lock();
    sub_0000000140B6B170(pWorker->tQueue);
    pWorker->tLock.Unlock();

    if (!sub_0000000140B6AF60(value))
        pWorker->bIdle = true;
}
