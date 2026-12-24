extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int uExitCode);

__declspec(noreturn) void sub_0000000140B58E80();

// 0x0000000140B58E80
void sub_0000000140B58E80()
{
    TerminateProcess(GetCurrentProcess(), 1);
    __assume(0);
}
