struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE__* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long dwExceptionCode, unsigned long dwExceptionFlags, unsigned long nNumberOfArguments, const unsigned long long* lpArguments);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* hProcess, unsigned int uExitCode);
// The unnamed import slot read from what it does: called with the exit code after TerminateProcess, as the usual
// fallback, so it is taken to be ExitProcess.
extern "C" __declspec(dllimport) void __stdcall ExitProcess(unsigned int uExitCode);   // 0x00000001415DC638

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000141399510();   // 0x0000000141399510
[[noreturn]] void sub_0000000141324E20();   // 0x0000000141324E20

extern bool g_0000000141F67FBC;   // 0x0000000141F67FBC

typedef void (*AssertAndCrash_141399530)(const char* szExpression, const char* szFile, int nLine);
typedef void (__stdcall *ExitProcess_141399530)(unsigned int uExitCode);

// The fatal assert: the first time, hands the assert to the host's AssertAndCrash export if it has one and breaks
// into a debugger; then raises exception 0xE0000001 with the three details and ends the process.
// 0x0000000141399530
[[noreturn]] void sub_0000000141399530(const char* szExpression, const char* szFile, int nLine)
{
    if (!g_0000000141F67FBC)
    {
        HINSTANCE__* hModule = GetModuleHandleW(nullptr);
        if (hModule)
        {
            AssertAndCrash_141399530 pfnAssert = (AssertAndCrash_141399530)GetProcAddress(hModule, "AssertAndCrash");
            if (pfnAssert)
                pfnAssert(szExpression, szFile, nLine);
        }
        sub_0000000141399510();
    }
    g_0000000141F67FBC = true;
    unsigned long long aArguments[3] = { (unsigned long long)szExpression, (unsigned long long)szFile, (unsigned long long)(long long)nLine };
    RaiseException(0xE0000001, 1, 3, aArguments);
    TerminateProcess(GetCurrentProcess(), 0xE0000001);
    ((ExitProcess_141399530)sub_00000001403264A0((void*)&ExitProcess))(0xE0000001);
    sub_0000000141324E20();
}
