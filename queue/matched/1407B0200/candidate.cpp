#include <intrin.h>
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Worker_1407B0200
{
    char aUnk00[0x20];
    void* hWake;                    // 0x20
    char aUnk28[0x8];
    volatile char bStop;            // 0x30
    char aUnk31[0x7];
    void* hThread;                  // 0x38
    void* volatile pBusy;           // 0x40
};
struct Network_14074FB60 { char aUnk00[0x70]; Worker_1407B0200* pWorker; };
extern Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088
extern volatile long g_0000000141D5BD18;       // 0x0000000141D5BD18
void sub_00000001407B0610(Worker_1407B0200* pWorker);   // 0x00000001407B0610

// Drops one user of the background worker; the last one stops it (waits up to 11 s for the thread), and if the thread
// ended, waits for in-flight work, then destroys and frees the worker.
// 0x00000001407B0200
void sub_00000001407B0200()
{
    if (_InterlockedExchangeAdd(&g_0000000141D5BD18, -1) - 1 > 0)
        return;
    if (!g_0000000141CFB088->pWorker)
        return;
    _InterlockedExchange8(&g_0000000141CFB088->pWorker->bStop, 1);
    SetEvent(g_0000000141CFB088->pWorker->hWake);
    Worker_1407B0200* pWorker = g_0000000141CFB088->pWorker;
    bool bEnded = WaitForSingleObject(pWorker->hThread, 11000) == 0;
    if (bEnded)
    {
        CloseHandle(pWorker->hThread);
        pWorker->hThread = 0;
    }
    pWorker = g_0000000141CFB088->pWorker;
    if (!bEnded)
    {
        if (pWorker->hThread)
        {
            CloseHandle(pWorker->hThread);
            pWorker->hThread = 0;
        }
        return;
    }
    if (pWorker)
    {
        while (pWorker->pBusy)
            _mm_pause();
        CloseHandle(pWorker->hWake);
        sub_00000001407B0610(pWorker);
        GetAllocator()->Free(pWorker);
    }
    g_0000000141CFB088->pWorker = 0;
}
