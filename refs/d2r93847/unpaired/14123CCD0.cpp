// Terminates the process with the given exit code.

extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int uExitCode);

// 0x000000014123CCD0
[[noreturn]] void sub_000000014123CCD0(unsigned int uExitCode)
{
    TerminateProcess(GetCurrentProcess(), uExitCode);
    __assume(0);
}
