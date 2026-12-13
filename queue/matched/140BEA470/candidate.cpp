extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int uExitCode);

// 0x0000000140BEA470
void sub_0000000140BEA470()
{
    TerminateProcess(GetCurrentProcess(), -1);
}
