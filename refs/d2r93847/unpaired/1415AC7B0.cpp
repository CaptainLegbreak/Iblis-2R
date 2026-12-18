// Stores the current thread's id (widened to 64 bits) through the pointer and returns 0.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// 0x00000001415AC7B0
int sub_00000001415AC7B0(unsigned long long* pThreadId)
{
    *pThreadId = GetCurrentThreadId();
    return 0;
}
