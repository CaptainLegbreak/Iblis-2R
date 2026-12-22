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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Worker_140821320
{
    char aUnk00[0x20];
    void* hWake;                    // 0x20
    char aUnk28[0x8];
    volatile char bStop;            // 0x30
    char aUnk31[0x7];
    void* hThread;                  // 0x38
    void* volatile pBusy;           // 0x40
};
struct Network_1407C0350 { char aUnk00[0x70]; Worker_140821320* pWorker; };
extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290
extern volatile long g_0000000141E4AFC8;       // 0x0000000141E4AFC8
void sub_0000000140821730(Worker_140821320* pWorker);   // 0x0000000140821730

// Drops one user of the background worker; the last one stops it (waits up to 11 s for the thread), and if the thread
// ended, waits for in-flight work, then destroys and frees the worker.
// 0x0000000140821320
void sub_0000000140821320()
{
    if (_InterlockedExchangeAdd(&g_0000000141E4AFC8, -1) - 1 > 0)
        return;
    if (!g_0000000141DEA290->pWorker)
        return;
    _InterlockedExchange8(&g_0000000141DEA290->pWorker->bStop, 1);
    SetEvent(g_0000000141DEA290->pWorker->hWake);
    Worker_140821320* pWorker = g_0000000141DEA290->pWorker;
    bool bEnded = WaitForSingleObject(pWorker->hThread, 11000) == 0;
    if (bEnded)
    {
        CloseHandle(pWorker->hThread);
        pWorker->hThread = 0;
    }
    pWorker = g_0000000141DEA290->pWorker;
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
        sub_0000000140821730(pWorker);
        GetAllocator()->Free(pWorker);
    }
    g_0000000141DEA290->pWorker = 0;
}
