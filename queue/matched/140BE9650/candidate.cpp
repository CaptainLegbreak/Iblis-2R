// ERRORMANAGER_LoadDbgHelp (Fog). Shape from Iblis-Codex's 1.14d body (0x00401B00, credit Codex); the x64 build asks
// for the wide and 64-bit DbgHelp entry points, adds the search-path, module-load and minidump ones, and (like 1.14d)
// releases the module with CloseHandle when an entry point is missing.
typedef int BOOL;
typedef void* HANDLE;
typedef struct HINSTANCE__* HMODULE;
typedef __int64 (*FARPROC)();

extern "C" __declspec(dllimport) HMODULE LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) FARPROC GetProcAddress(HMODULE hModule, const char* lpProcName);
extern "C" __declspec(dllimport) BOOL CloseHandle(HANDLE hObject);

extern HMODULE ghDbgHelp;   // 0x0000000141F2E908
extern FARPROC gpfnEnumerateLoadedModulesW64;   // 0x0000000141F2E930
extern FARPROC gpfnStackWalk64;   // 0x0000000141F3E9E0
extern FARPROC gpfnSymFunctionTableAccess64;   // 0x0000000141F2E9A0
extern FARPROC gpfnSymGetLineFromAddrW64;   // 0x0000000141F2E968
extern FARPROC gpfnSymGetModuleBase64;   // 0x0000000141F2E950
extern FARPROC gpfnSymGetModuleInfoW64;   // 0x0000000141F2E9A8
extern FARPROC gpfnSymGetOptions;   // 0x0000000141F2E918
extern FARPROC gpfnSymGetSymFromAddr64;   // 0x0000000141F2E928
extern FARPROC gpfnSymInitializeW;   // 0x0000000141F3E9B0
extern FARPROC gpfnSymCleanup;   // 0x0000000141F3E9E8
extern FARPROC gpfnSymSetOptions;   // 0x0000000141F2E958
extern FARPROC gpfnSymEnumerateModulesW64;   // 0x0000000141F2E948
extern FARPROC gpfnSymSetSearchPathW;   // 0x0000000141F2E910
extern FARPROC gpfnSymFindFileInPathW;   // 0x0000000141F2E938
extern FARPROC gpfnSymLoadModuleExW;   // 0x0000000141F3E9F8
extern FARPROC gpfnSymUnloadModule64;   // 0x0000000141F2E920
extern FARPROC gpfnMiniDumpWriteDump;   // 0x0000000141F2E960

// 0x0000000140BE9650
bool ERRORMANAGER_LoadDbgHelp()
{
    if (ghDbgHelp)
    {
        return true;
    }

    HMODULE hModule = LoadLibraryW(L"DbgHelp.dll");
    if (!hModule)
    {
        return false;
    }

    if (!(gpfnEnumerateLoadedModulesW64 = GetProcAddress(hModule, "EnumerateLoadedModulesW64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnStackWalk64 = GetProcAddress(hModule, "StackWalk64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymFunctionTableAccess64 = GetProcAddress(hModule, "SymFunctionTableAccess64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetLineFromAddrW64 = GetProcAddress(hModule, "SymGetLineFromAddrW64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetModuleBase64 = GetProcAddress(hModule, "SymGetModuleBase64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetModuleInfoW64 = GetProcAddress(hModule, "SymGetModuleInfoW64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetOptions = GetProcAddress(hModule, "SymGetOptions")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymGetSymFromAddr64 = GetProcAddress(hModule, "SymGetSymFromAddr64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymInitializeW = GetProcAddress(hModule, "SymInitializeW")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymCleanup = GetProcAddress(hModule, "SymCleanup")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymSetOptions = GetProcAddress(hModule, "SymSetOptions")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymEnumerateModulesW64 = GetProcAddress(hModule, "SymEnumerateModulesW64")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymSetSearchPathW = GetProcAddress(hModule, "SymSetSearchPathW")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymFindFileInPathW = GetProcAddress(hModule, "SymFindFileInPathW")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymLoadModuleExW = GetProcAddress(hModule, "SymLoadModuleExW")))
    {
        CloseHandle(hModule);
        return false;
    }
    if (!(gpfnSymUnloadModule64 = GetProcAddress(hModule, "SymUnloadModule64")))
    {
        CloseHandle(hModule);
        return false;
    }

    gpfnMiniDumpWriteDump = GetProcAddress(hModule, "MiniDumpWriteDump");
    ghDbgHelp = hModule;
    return true;
}
