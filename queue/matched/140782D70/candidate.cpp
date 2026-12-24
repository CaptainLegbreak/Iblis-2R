struct MEMORYSTATUSEX
{
    unsigned long dwLength;
    unsigned long dwMemoryLoad;
    unsigned long long ullTotalPhys;
    unsigned long long ullAvailPhys;
    unsigned long long ullTotalPageFile;
    unsigned long long ullAvailPageFile;
    unsigned long long ullTotalVirtual;
    unsigned long long ullAvailVirtual;
    unsigned long long ullAvailExtendedVirtual;
};
extern "C" __declspec(dllimport) int __stdcall GlobalMemoryStatusEx(MEMORYSTATUSEX* lpBuffer);

struct System_140782D70;

// Returns the available physical, page-file or virtual memory.
// 0x0000000140782D70
unsigned long long sub_0000000140782D70(System_140782D70* pSystem, int nType)
{
    MEMORYSTATUSEX tStatus;
    tStatus.dwLength = sizeof(tStatus);
    GlobalMemoryStatusEx(&tStatus);
    unsigned long long nResult = 0;
    switch (nType)
    {
    case 0:
        nResult = tStatus.ullAvailPhys;
        break;
    case 1:
        nResult = tStatus.ullAvailPageFile;
        break;
    case 2:
        nResult = tStatus.ullAvailVirtual;
        break;
    }
    return nResult;
}
