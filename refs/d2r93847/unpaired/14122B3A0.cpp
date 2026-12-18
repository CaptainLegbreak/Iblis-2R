// Runs 0x14122AFB0 on the current thread.

extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
void sub_000000014122AFB0(void* hThread, int nValue);   // 0x000000014122AFB0

// 0x000000014122B3A0
void sub_000000014122B3A0(int nValue)
{
    sub_000000014122AFB0(GetCurrentThread(), nValue);
}
