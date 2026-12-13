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

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

// 0x000000014130D160
void sub_000000014130D160(Runner* pRunner)
{
    _InterlockedExchange64(&g_0000000141EBD620, GetCurrentThreadId());
    pRunner->tWorker.Begin(0);
    pRunner->tWorker.Run();
}
