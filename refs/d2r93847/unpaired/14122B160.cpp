// The id of the thread whose handle the object keeps at +0x00, widened to 64 bits.

struct sub_000000014122B160_Thread
{
    void* hThread;                                   // +0x00
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetThreadId(void* hThread);

// 0x000000014122B160
unsigned long long sub_000000014122B160(const sub_000000014122B160_Thread* pThread)
{
    return GetThreadId(pThread->hThread);
}
