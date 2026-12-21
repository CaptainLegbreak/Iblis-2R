// Reads the processor's maximum clock rate, in Hz, through powrprof's CallNtPowerInformation,
// sizing the record array by the processor count from GetSystemInfo.
#include <malloc.h>

typedef void* HMODULE;
typedef long long (__stdcall* FARPROC)();

struct SystemInfo_140BC9230
{
    unsigned short wProcessorArchitecture;  // 0x00
    unsigned short wReserved;               // 0x02
    unsigned long dwPageSize;               // 0x04
    void* lpMinimumApplicationAddress;      // 0x08
    void* lpMaximumApplicationAddress;      // 0x10
    unsigned long long dwActiveProcessorMask; // 0x18
    unsigned long dwNumberOfProcessors;     // 0x20
    unsigned long dwProcessorType;          // 0x24
    unsigned long dwAllocationGranularity;  // 0x28
    unsigned short wProcessorLevel;         // 0x2C
    unsigned short wProcessorRevision;      // 0x2E
};

struct ProcessorPowerInfo_140BC9230
{
    unsigned long Number;           // 0x00
    unsigned long MaxMhz;           // 0x04
    unsigned long CurrentMhz;       // 0x08
    unsigned long MhzLimit;         // 0x0C
    unsigned long MaxIdleState;     // 0x10
    unsigned long CurrentIdleState; // 0x14
};

extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryW(const wchar_t*);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE, const char*);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE);
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo_140BC9230*);
extern const wchar_t g_0000000141788078[]; // 0x0000000141788078

typedef long (__stdcall* CallNtPowerInformation_t)(int, void*, unsigned long, void*, unsigned long);

// 0x0000000140BC9230
bool sub_0000000140BC9230(unsigned long long* pHz)
{
    HMODULE hModule = LoadLibraryW(g_0000000141788078);
    if (!hModule)
        return false;

    bool bResult;
    CallNtPowerInformation_t pfnQuery = reinterpret_cast<CallNtPowerInformation_t>(GetProcAddress(hModule, "CallNtPowerInformation"));
    if (pfnQuery)
    {
        SystemInfo_140BC9230 info = {};
        GetSystemInfo(&info);
        ProcessorPowerInfo_140BC9230* pInfo = static_cast<ProcessorPowerInfo_140BC9230*>(_alloca(info.dwNumberOfProcessors * sizeof(ProcessorPowerInfo_140BC9230)));
        if (pfnQuery(11, nullptr, 0, pInfo, info.dwNumberOfProcessors * sizeof(ProcessorPowerInfo_140BC9230)) != 0)
            goto Failed;
        *pHz = static_cast<unsigned long long>(pInfo[0].MaxMhz) * 1000000;
        bResult = true;
    }
    else
    {
Failed:
        bResult = false;
    }
    FreeLibrary(hModule);
    return bResult;
}
