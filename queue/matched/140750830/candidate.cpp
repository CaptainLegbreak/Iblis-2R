// 0x0000000140750830  a worker thread's entry: names the thread, applies its affinity and priority, runs, then deletes itself
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall GetProcessAffinityMask(void* hProcess, unsigned long long* pProcessMask, unsigned long long* pSystemMask);
extern "C" __declspec(dllimport) unsigned long long __stdcall SetThreadAffinityMask(void* hThread, unsigned long long nMask);
extern "C" __declspec(dllimport) int __stdcall GetThreadPriority(void* hThread);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* hThread, int nPriority);

void sub_0000000140B4CEE0(const char* szName);   // 0x0000000140B4CEE0
extern const int g_000000014169BDC0[];   // 0x000000014169BDC0

struct Thread_140750830
{
    virtual void Delete(unsigned int nFlags);
    virtual void Run();

    char szName[0x24];                      // 0x08
    unsigned int nAffinity;                 // 0x2C
    int nPriority;                          // 0x30
};

// 0x0000000140750830
unsigned int sub_0000000140750830(Thread_140750830* pThread)
{
    if (pThread->szName[0])
        sub_0000000140B4CEE0(pThread->szName);
    if (unsigned int nAffinity = pThread->nAffinity)
    {
        unsigned long long nMask = nAffinity;
        void* hThread = GetCurrentThread();
        unsigned long long nProcessMask, nSystemMask;
        if (GetProcessAffinityMask(GetCurrentProcess(), &nProcessMask, &nSystemMask))
            nMask &= nProcessMask;
        SetThreadAffinityMask(hThread, nMask);
    }
    int nPriority = pThread->nPriority;
    if (nPriority != 4)
    {
        void* hThread = GetCurrentThread();
        SetThreadPriority(hThread, nPriority == 0 ? GetThreadPriority(GetCurrentThread()) : g_000000014169BDC0[nPriority]);
    }
    pThread->Run();
    pThread->Delete(1);
    return 0;
}
