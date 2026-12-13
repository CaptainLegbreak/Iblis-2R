// Picks the system clock read once: GetSystemTimePreciseAsFileTime when kernel32 has it and it returns a non-zero
// time, otherwise GetSystemTimeAsFileTime; stores the choice in g_0000000141D1CA40 and fills pFileTime.
typedef unsigned int uint32_t;
typedef void* HMODULE;
typedef long long (__stdcall* FARPROC)();

struct D2FileTimeStrc
{
    uint32_t dwLowDateTime;                 // 0x00
    uint32_t dwHighDateTime;                // 0x04
};

extern "C" __declspec(dllimport) HMODULE __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE hModule, const char* lpProcName);
extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(D2FileTimeStrc* pFileTime);

typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

// 0x0000000140BC6BF0
void sub_0000000140BC6BF0(D2FileTimeStrc* pFileTime)
{
    D2GetSystemTimeFn pfnPrecise = (D2GetSystemTimeFn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetSystemTimePreciseAsFileTime");
    if (pfnPrecise)
    {
        pfnPrecise(pFileTime);
        if (pFileTime->dwHighDateTime || pFileTime->dwLowDateTime)
        {
            g_0000000141D1CA40 = pfnPrecise;
            return;
        }
    }
    D2GetSystemTimeFn pfnSystem = GetSystemTimeAsFileTime;
    g_0000000141D1CA40 = pfnSystem;
    pfnSystem(pFileTime);
}
