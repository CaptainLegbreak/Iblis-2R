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

extern HMODULE ghDbgHelp;   // 0x0000000141E3F698
extern FARPROC gpfnEnumerateLoadedModulesW64;   // 0x0000000141E3F6C0
extern FARPROC gpfnStackWalk64;   // 0x0000000141E4F770
extern FARPROC gpfnSymFunctionTableAccess64;   // 0x0000000141E3F730
extern FARPROC gpfnSymGetLineFromAddrW64;   // 0x0000000141E3F6F8
extern FARPROC gpfnSymGetModuleBase64;   // 0x0000000141E3F6E0
extern FARPROC gpfnSymGetModuleInfoW64;   // 0x0000000141E3F738
extern FARPROC gpfnSymGetOptions;   // 0x0000000141E3F6A8
extern FARPROC gpfnSymGetSymFromAddr64;   // 0x0000000141E3F6B8
extern FARPROC gpfnSymInitializeW;   // 0x0000000141E4F740
extern FARPROC gpfnSymCleanup;   // 0x0000000141E4F778
extern FARPROC gpfnSymSetOptions;   // 0x0000000141E3F6E8
extern FARPROC gpfnSymEnumerateModulesW64;   // 0x0000000141E3F6D8
extern FARPROC gpfnSymSetSearchPathW;   // 0x0000000141E3F6A0
extern FARPROC gpfnSymFindFileInPathW;   // 0x0000000141E3F6C8
extern FARPROC gpfnSymLoadModuleExW;   // 0x0000000141E4F788
extern FARPROC gpfnSymUnloadModule64;   // 0x0000000141E3F6B0
extern FARPROC gpfnMiniDumpWriteDump;   // 0x0000000141E3F6F0

// 0x0000000140B6EA60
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
