// The current thread's id, widened to 64 bits.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// 0x000000014122B140
unsigned long long sub_000000014122B140()
{
    return GetCurrentThreadId();
}
