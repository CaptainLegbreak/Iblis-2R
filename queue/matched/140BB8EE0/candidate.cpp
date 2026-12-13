typedef unsigned long DWORD;
typedef unsigned long long DWORDLONG;
typedef int BOOL;
struct _MEMORYSTATUSEX
{
    DWORD dwLength;
    DWORD dwMemoryLoad;
    DWORDLONG ullTotalPhys;
    DWORDLONG ullAvailPhys;
    DWORDLONG ullTotalPageFile;
    DWORDLONG ullAvailPageFile;
    DWORDLONG ullTotalVirtual;
    DWORDLONG ullAvailVirtual;
    DWORDLONG ullAvailExtendedVirtual;
};
extern "C" __declspec(dllimport) BOOL __stdcall GlobalMemoryStatusEx(_MEMORYSTATUSEX* lpBuffer);

// 0x0000000140BB8EE0
unsigned long long sub_0000000140BB8EE0()
{
    _MEMORYSTATUSEX tStatus = { sizeof(tStatus) };
    GlobalMemoryStatusEx(&tStatus);
    return tStatus.ullTotalPhys;
}
