typedef void* HMODULE;
typedef long long (__stdcall* FARPROC)();
extern "C" __declspec(dllimport) HMODULE __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* lpProcName);

typedef long (__stdcall* NtQueryInformationThread_t)(void* hThread, int nClass, void* pInfo, unsigned long nLength, unsigned long* pReturnLength);

extern NtQueryInformationThread_t g_0000000141D1CA50;   // 0x0000000141D1CA50

// Resolves NtQueryInformationThread from ntdll, caches it and calls it.
// 0x0000000140BCE100
long sub_0000000140BCE100(void* hThread, int nClass, void* pInfo, unsigned long nLength, unsigned long* pReturnLength)
{
    NtQueryInformationThread_t pfn = (NtQueryInformationThread_t)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationThread");
    if (!pfn)
        return 0;
    g_0000000141D1CA50 = pfn;
    return pfn(hThread, nClass, pInfo, nLength, pReturnLength);
}
