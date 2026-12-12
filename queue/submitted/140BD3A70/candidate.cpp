extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int uExitCode);

__declspec(noreturn) void sub_0000000140BD3A70();

// 0x0000000140BD3A70
void sub_0000000140BD3A70()
{
    TerminateProcess(GetCurrentProcess(), 1);
    __assume(0);
}
