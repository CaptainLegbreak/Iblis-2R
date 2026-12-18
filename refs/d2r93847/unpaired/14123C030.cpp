// Fatal error: reports through 0x14123CBD0 (not continuable, flag 1) and ends the process with exit code 1.

extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int uExitCode);
void sub_000000014123CBD0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, bool bContinue, int nFlags, void* pArg6);   // 0x000000014123CBD0

// 0x000000014123C030
void sub_000000014123C030(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6)
{
    sub_000000014123CBD0(pArg1, pArg2, pArg3, pArg4, pArg5, false, 1, pArg6);
    ExitProcess(1);
}
