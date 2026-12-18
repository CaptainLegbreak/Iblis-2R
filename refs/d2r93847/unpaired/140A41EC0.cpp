// Runs 0x140A41EE0 on the current thread.

extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
void sub_0000000140A41EE0(void* hThread, void* pArg);   // 0x0000000140A41EE0

// 0x0000000140A41EC0
void sub_0000000140A41EC0(void* pArg)
{
    sub_0000000140A41EE0(GetCurrentThread(), pArg);
}
