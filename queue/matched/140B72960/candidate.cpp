// ERRORMANAGER_EnumModulesPsapi (Fog). Shape from Iblis-Codex's 1.14d body (0x00404C60, credit Codex). In D2R the
// Toolhelp walk (Codex's ERRORMANAGER_EnumModulesToolhelp) is inlined after it as the fallback, and the loader-list
// walk follows when no snapshot can be taken. LTCG dropped the unused first argument of both callees
// (build/ltcg_dropped_args.json).
typedef unsigned char uint8_t;
typedef unsigned long DWORD;
typedef void* HANDLE;
typedef struct HINSTANCE__* HMODULE;
typedef int BOOL;
typedef __int64 (*FARPROC)();

struct MODULEINFO
{
    void* lpBaseOfDll;                      // 0x00
    DWORD SizeOfImage;                      // 0x08
    void* EntryPoint;                       // 0x10
};

struct MODULEENTRY32W
{
    DWORD dwSize;                           // 0x00
    DWORD th32ModuleID;                     // 0x04
    DWORD th32ProcessID;                    // 0x08
    DWORD GlblcntUsage;                     // 0x0C
    DWORD ProccntUsage;                     // 0x10
    uint8_t* modBaseAddr;                   // 0x18
    DWORD modBaseSize;                      // 0x20
    HMODULE hModule;                        // 0x28
    wchar_t szModule[256];                  // 0x30
    wchar_t szExePath[260];                 // 0x230
};

typedef BOOL (*EnumProcessModulesFn)(HANDLE hProcess, HMODULE* lphModule, DWORD cb, DWORD* lpcbNeeded);
typedef BOOL (*GetModuleInformationFn)(HANDLE hProcess, HMODULE hModule, MODULEINFO* lpmodinfo, DWORD cb);
typedef DWORD (*GetModuleBaseNameWFn)(HANDLE hProcess, HMODULE hModule, wchar_t* lpBaseName, DWORD nSize);

extern "C" __declspec(dllimport) HANDLE GetCurrentProcess();
extern "C" __declspec(dllimport) HMODULE LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) FARPROC GetProcAddress(HMODULE hModule, const char* lpProcName);
extern "C" __declspec(dllimport) BOOL FreeLibrary(HMODULE hLibModule);
extern "C" __declspec(dllimport) HANDLE CreateToolhelp32Snapshot(DWORD dwFlags, DWORD th32ProcessID);
extern "C" __declspec(dllimport) BOOL Module32FirstW(HANDLE hSnapshot, MODULEENTRY32W* lpme);
extern "C" __declspec(dllimport) BOOL Module32NextW(HANDLE hSnapshot, MODULEENTRY32W* lpme);
extern "C" __declspec(dllimport) BOOL CloseHandle(HANDLE hObject);

bool ERRORMANAGER_VisitModule(void* pUnused, void* pContext, void* pBase, const wchar_t* wszName, int nLength);   // 0x0000000140B72780
bool ERRORMANAGER_EnumModulesLdr(void* pUnused, void* pContext);   // 0x0000000140B728D0
extern HMODULE gahPsapiModules[1024];   // 0x0000000141FCC490

inline bool ERRORMANAGER_EnumModulesPsapiInner(void* pContext)
{
    HANDLE hProcess = GetCurrentProcess();
    HMODULE hPsapi = LoadLibraryW(L"psapi.dll");
    if (!hPsapi)
    {
        return false;
    }

    EnumProcessModulesFn pfnEnumProcessModules = (EnumProcessModulesFn)GetProcAddress(hPsapi, "EnumProcessModules");
    GetModuleInformationFn pfnGetModuleInformation = (GetModuleInformationFn)GetProcAddress(hPsapi, "GetModuleInformation");
    GetModuleBaseNameWFn pfnGetModuleBaseNameW = (GetModuleBaseNameWFn)GetProcAddress(hPsapi, "GetModuleBaseNameW");
    if (pfnEnumProcessModules && pfnGetModuleInformation && pfnGetModuleBaseNameW)
    {
        DWORD cbNeeded;
        if (pfnEnumProcessModules(hProcess, gahPsapiModules, sizeof(gahPsapiModules), &cbNeeded))
        {
            const unsigned int nCount = cbNeeded / sizeof(HMODULE);
            HMODULE* phModule = gahPsapiModules;
            for (unsigned int i = 0; i < nCount; ++i, ++phModule)
            {
                MODULEINFO tInfo;
                if (pfnGetModuleInformation(hProcess, *phModule, &tInfo, sizeof(tInfo)))
                {
                    wchar_t wszName[0x104];
                    if (!pfnGetModuleBaseNameW(hProcess, *phModule, wszName, 0x104))
                    {
                        wszName[0] = 0;
                    }

                    if (!ERRORMANAGER_VisitModule(nullptr, pContext, tInfo.lpBaseOfDll, wszName, -1))
                    {
                        break;
                    }
                }
            }
            FreeLibrary(hPsapi);
            return true;
        }
    }

    FreeLibrary(hPsapi);
    return false;
}

inline bool ERRORMANAGER_EnumModulesToolhelp(void* pContext)
{
    HANDLE hSnapshot = CreateToolhelp32Snapshot(8, 0);
    if (hSnapshot == (HANDLE)-1)
    {
        return false;
    }

    MODULEENTRY32W tEntry;
    tEntry.dwSize = sizeof(tEntry);
    if (Module32FirstW(hSnapshot, &tEntry))
    {
        do
        {
            if (!ERRORMANAGER_VisitModule(nullptr, pContext, tEntry.modBaseAddr, tEntry.szModule, -1))
            {
                break;
            }
            tEntry.dwSize = sizeof(tEntry);
        }
        while (Module32NextW(hSnapshot, &tEntry));
    }
    CloseHandle(hSnapshot);
    return true;
}

// 0x0000000140B72960
void ERRORMANAGER_EnumModulesPsapi(void* pUnused, void* pContext)
{
    if (!ERRORMANAGER_EnumModulesPsapiInner(pContext) && !ERRORMANAGER_EnumModulesToolhelp(pContext))
    {
        ERRORMANAGER_EnumModulesLdr(nullptr, pContext);
    }
}
