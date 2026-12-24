struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE__* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long dwExceptionCode, unsigned long dwExceptionFlags, unsigned long nNumberOfArguments, const unsigned long long* lpArguments);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int uExitCode);
// The unnamed import slot read from what it does: called with the exit code after TerminateProcess, as the usual
// fallback, so it is taken to be ExitProcess.
extern "C" __declspec(dllimport) void __stdcall ExitProcess(unsigned int uExitCode);   // 0x000000014154E630

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_000000014130A6B0();   // 0x000000014130A6B0
[[noreturn]] void sub_000000014129E870();   // 0x000000014129E870

extern bool g_0000000141E78D4C;   // 0x0000000141E78D4C

typedef void (*AssertAndCrash_14130A6D0)(const char* szExpression, const char* szFile, int nLine);
typedef void (__stdcall *ExitProcess_14130A6D0)(unsigned int uExitCode);

// The fatal assert: the first time, hands the assert to the host's AssertAndCrash export if it has one and breaks
// into a debugger; then raises exception 0xE0000001 with the three details and ends the process.
// 0x000000014130A6D0
[[noreturn]] void sub_000000014130A6D0(const char* szExpression, const char* szFile, int nLine)
{
    if (!g_0000000141E78D4C)
    {
        HINSTANCE__* hModule = GetModuleHandleW(nullptr);
        if (hModule)
        {
            AssertAndCrash_14130A6D0 pfnAssert = (AssertAndCrash_14130A6D0)GetProcAddress(hModule, "AssertAndCrash");
            if (pfnAssert)
                pfnAssert(szExpression, szFile, nLine);
        }
        sub_000000014130A6B0();
    }
    g_0000000141E78D4C = true;
    unsigned long long aArguments[3] = { (unsigned long long)szExpression, (unsigned long long)szFile, (unsigned long long)(long long)nLine };
    RaiseException(0xE0000001, 1, 3, aArguments);
    TerminateProcess(GetCurrentProcess(), 0xE0000001);
    ((ExitProcess_14130A6D0)sub_00000001402DCFB0((void*)&ExitProcess))(0xE0000001);
    sub_000000014129E870();
}
