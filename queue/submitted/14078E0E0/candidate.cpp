// iblis: std:c++17
#include <atomic>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
typedef unsigned long (__stdcall* ThreadMain_14078E0E0)(void* pParameter);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* lpThreadAttributes, unsigned long long dwStackSize, ThreadMain_14078E0E0 lpStartAddress, void* lpParameter, unsigned long dwCreationFlags, unsigned long* lpThreadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* hThread, int nPriority);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread);

struct Worker_14078D650;
unsigned int sub_000000014078D650(Worker_14078D650* pWorker);   // 0x000000014078D650
struct ProcessorSet_14078D140;
bool sub_000000014078D140(void* hThread, const ProcessorSet_14078D140* pSet);   // 0x000000014078D140

// A thread's own number and its entry's, its handle, and what it runs for.
struct ThreadId_14078E0E0
{
    unsigned int nThreadId;                 // 0x00
    unsigned int nExtra;                    // 0x04
};
struct ThreadSlot_140E59EF0
{
    ThreadId_14078E0E0 tId;                 // 0x00
    void* hThread;                          // 0x08
    void* pWorker;                          // 0x10

    __forceinline bool IsFree() const { return !(tId.nThreadId != 0 && hThread != nullptr); }
};
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0
extern int g_0000000141D3BBE0;   // 0x0000000141D3BBE0
extern unsigned int g_0000000141D3BBE4;   // 0x0000000141D3BBE4
extern CRITICAL_SECTION g_0000000141D3BBE8;   // 0x0000000141D3BBE8
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const int g_0000000141579A30[];   // 0x0000000141579A30

struct Lock_14078E0E0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_14078E0E0(CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_14078E0E0() { LeaveCriticalSection(pSection); }
};

// Puts a thread in the table of the known ones. Returns its slot, or the invalid one when there is no room.
static __forceinline unsigned int AddThread_14078E0E0(const ThreadSlot_140E59EF0& tThread)
{
    Lock_14078E0E0 tLock(&g_0000000141D3BBE8);
    for (unsigned int i = g_0000000141D3BBE4; i < 0x80; ++i)
    {
        ThreadSlot_140E59EF0& rSlot = g_0000000141D3AFD0[i];
        if (rSlot.IsFree())
        {
            // non-original: two empty loops, no code; they decide the order of the two registers in one address
            for (unsigned int nOnce = 1; nOnce; --nOnce) {}
            int nNone = 0;
            int& rNone = nNone;
            for (; rNone < 0; ++rNone) {}
            unsigned int nFirst = g_0000000141D3BBE4;
            do
                ++nFirst;
            while (nFirst < 0x80 && !g_0000000141D3AFD0[nFirst].IsFree());
            g_0000000141D3BBE4 = nFirst;
            if (i != (unsigned int)g_0000000141C48F60)
            {
                g_0000000141D3AFD0[i] = tThread;
                ++g_0000000141D3BBE0;
            }
            return i;
        }
    }
    g_0000000141D3BBE4 = 0x80;
    return g_0000000141C48F60;
}

struct Worker_14078E0E0
{
    void* pVtbl;                            // 0x00
    int nRefs;                              // 0x08
    int n0C;                                // 0x0C
    unsigned int nSlot;                     // 0x10
    int nPriority;                          // 0x14
    char aProcessors[0x20];                 // 0x18
    ThreadId_14078E0E0 tId;                 // 0x38
    void* hThread;                          // 0x40
    unsigned int nStackSize;                // 0x48
    std::atomic<bool> bRunning;             // 0x4C

    __forceinline bool IsRunning() const { return bRunning.load(); }
    __forceinline void Start()
    {
        if (hThread)
        {
            CloseHandle(hThread);
            hThread = nullptr;
        }
        *(bool*)&bRunning = true;
        hThread = CreateThread(nullptr, nStackSize, (ThreadMain_14078E0E0)sub_000000014078D650, this, 4, (unsigned long*)&tId.nThreadId);
        if (hThread)
        {
            ThreadSlot_140E59EF0 tThread;
            tThread.tId.nThreadId = tId.nThreadId;
            tThread.tId.nExtra = tId.nExtra;
            tThread.hThread = hThread;
            tThread.pWorker = this;
            nSlot = AddThread_14078E0E0(tThread);
            SetThreadPriority(g_0000000141D3AFD0[nSlot].hThread, g_0000000141579A30[nPriority]);
            sub_000000014078D140(g_0000000141D3AFD0[nSlot].hThread, (const ProcessorSet_14078D140*)aProcessors);
            ResumeThread(hThread);
        }
        else
            bRunning.store(false, std::memory_order_relaxed);
    }
};

struct Pool_14078E0E0
{
    char a00[0x18];                         // 0x00
    Worker_14078E0E0** ppWorkers;           // 0x18
    unsigned int nWorkers;                  // 0x20

    void sub_000000014078E0E0();
};

// Starts the worker threads that don't run yet.
// 0x000000014078E0E0
void Pool_14078E0E0::sub_000000014078E0E0()
{
    for (unsigned int i = 0; i < nWorkers; ++i)
    {
        if (!ppWorkers[i]->bRunning.load())
            ppWorkers[i]->Start();
    }
}
