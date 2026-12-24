// Returns the id of the given process's parent, or 0 when it has none, it cannot be opened, or the process with
// that id started after this one (the id was reused, so it is not really the parent).
typedef unsigned long DWORD;
typedef void* HANDLE;
typedef int BOOL;

struct PROCESSENTRY32W
{
    DWORD dwSize;                           // 0x00
    DWORD cntUsage;                         // 0x04
    DWORD th32ProcessID;                    // 0x08
    unsigned long long th32DefaultHeapID;   // 0x10
    DWORD th32ModuleID;                     // 0x18
    DWORD cntThreads;                       // 0x1C
    DWORD th32ParentProcessID;              // 0x20
    long pcPriClassBase;                    // 0x24
    DWORD dwFlags;                          // 0x28
    wchar_t szExeFile[260];                 // 0x2C
};

struct FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

extern "C" __declspec(dllimport) HANDLE CreateToolhelp32Snapshot(DWORD dwFlags, DWORD th32ProcessID);
extern "C" __declspec(dllimport) BOOL Process32FirstW(HANDLE hSnapshot, PROCESSENTRY32W* lppe);
extern "C" __declspec(dllimport) BOOL Process32NextW(HANDLE hSnapshot, PROCESSENTRY32W* lppe);
extern "C" __declspec(dllimport) BOOL CloseHandle(HANDLE hObject);
extern "C" __declspec(dllimport) HANDLE OpenProcess(DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwProcessId);
extern "C" __declspec(dllimport) HANDLE GetCurrentProcess();
extern "C" __declspec(dllimport) BOOL GetProcessTimes(HANDLE hProcess, FILETIME* lpCreationTime, FILETIME* lpExitTime, FILETIME* lpKernelTime, FILETIME* lpUserTime);

// 0x0000000140B3EDB0
DWORD sub_0000000140B3EDB0(DWORD nProcessId)
{
    HANDLE hSnapshot = CreateToolhelp32Snapshot(2, 0);
    if (hSnapshot == (HANDLE)-1)
        return 0;
    DWORD nParentId = 0;
    PROCESSENTRY32W tEntry;
    tEntry.dwSize = sizeof(tEntry);
    if (Process32FirstW(hSnapshot, &tEntry))
    {
        do
        {
            if (nProcessId == tEntry.th32ProcessID)
            {
                nParentId = tEntry.th32ParentProcessID;
                break;
            }
        } while (Process32NextW(hSnapshot, &tEntry));
    }
    CloseHandle(hSnapshot);
    HANDLE hParent = OpenProcess(0x410, 0, nParentId);
    if (!hParent)
        return 0;
    FILETIME tUnused;
    unsigned long long nOwnCreation;
    unsigned long long nParentCreation;
    GetProcessTimes(GetCurrentProcess(), (FILETIME*)&nOwnCreation, &tUnused, &tUnused, &tUnused);
    GetProcessTimes(hParent, (FILETIME*)&nParentCreation, &tUnused, &tUnused, &tUnused);
    if (nParentCreation > nOwnCreation)
        nParentId = 0;
    CloseHandle(hParent);
    return nParentId;
}
