extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" long long _InterlockedExchange64(long long volatile* pTarget, long long nValue);
#pragma intrinsic(_InterlockedExchange64)

class Worker
{
public:
    virtual void Slot0();
    virtual void Begin(int nFlags);
    virtual void Run();
};

struct Runner
{
    void* pVtable;
    Worker tWorker;
};

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

// 0x0000000141287C80
void sub_0000000141287C80(Runner* pRunner)
{
    _InterlockedExchange64(&g_0000000141DCE268, GetCurrentThreadId());
    pRunner->tWorker.Begin(0);
    pRunner->tWorker.Run();
}
