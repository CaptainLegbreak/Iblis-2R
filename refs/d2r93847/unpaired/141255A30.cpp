// Terminates the current process with the given exit code.

extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int nExitCode);

// 0x0000000141255A30
void sub_0000000141255A30(unsigned int nExitCode)
{
    TerminateProcess(GetCurrentProcess(), nExitCode);
}
