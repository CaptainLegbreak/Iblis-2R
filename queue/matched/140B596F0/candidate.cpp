typedef void* (*DbgProc)();

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** pLock);
extern "C" __declspec(dllimport) void* GetModuleHandleW(const wchar_t* szModuleName);
extern "C" __declspec(dllimport) void* LoadLibraryW(const wchar_t* szFileName);
extern "C" __declspec(dllimport) DbgProc GetProcAddress(void* hModule, const char* szProcName);
extern "C" __declspec(dllimport) int FreeLibrary(void* hModule);

extern void* g_0000000141D64550;   // 0x0000000141D64550
extern const wchar_t g_000000014169CE68[];   // 0x000000014169CE68

struct DbgHelpStrc
{
    void* hModule;
    int nRefs;
    DbgProc pStackWalk64;
    DbgProc pSymFunctionTableAccess64;
    DbgProc pSymGetLineFromAddrW64;
    DbgProc pSymGetModuleBase64;
    DbgProc pSymGetModuleInfoW64;
    DbgProc pSymGetOptions;
    DbgProc pSymGetSymFromAddr64;
    DbgProc pSymInitializeW;
    DbgProc pSymCleanup;
    DbgProc pSymSetOptions;
    DbgProc pSymEnumerateModulesW64;
    DbgProc pSymEnumerateSymbolsW64;
    DbgProc pMiniDumpWriteDump;
};

// 0x0000000140B596F0
int sub_0000000140B596F0_Load(DbgHelpStrc* pThis)
{
    ++pThis->nRefs;
    if (pThis->hModule)
        return 1;

    AcquireSRWLockExclusive(&g_0000000141D64550);

    int nResult;
    void* hModule = GetModuleHandleW(g_000000014169CE68);
    bool bLoaded = false;
    if (!hModule)
    {
        hModule = LoadLibraryW(g_000000014169CE68);
        bLoaded = hModule != nullptr;
    }

    if (hModule
        && (pThis->pStackWalk64 = GetProcAddress(hModule, "StackWalk64")) != nullptr
        && (pThis->pSymFunctionTableAccess64 = GetProcAddress(hModule, "SymFunctionTableAccess64")) != nullptr
        && (pThis->pSymGetLineFromAddrW64 = GetProcAddress(hModule, "SymGetLineFromAddrW64")) != nullptr
        && (pThis->pSymGetModuleBase64 = GetProcAddress(hModule, "SymGetModuleBase64")) != nullptr
        && (pThis->pSymGetModuleInfoW64 = GetProcAddress(hModule, "SymGetModuleInfoW64")) != nullptr
        && (pThis->pSymGetOptions = GetProcAddress(hModule, "SymGetOptions")) != nullptr
        && (pThis->pSymGetSymFromAddr64 = GetProcAddress(hModule, "SymGetSymFromAddr64")) != nullptr
        && (pThis->pSymInitializeW = GetProcAddress(hModule, "SymInitializeW")) != nullptr
        && (pThis->pSymCleanup = GetProcAddress(hModule, "SymCleanup")) != nullptr
        && (pThis->pSymSetOptions = GetProcAddress(hModule, "SymSetOptions")) != nullptr
        && (pThis->pSymEnumerateModulesW64 = GetProcAddress(hModule, "SymEnumerateModulesW64")) != nullptr
        && (pThis->pSymEnumerateSymbolsW64 = GetProcAddress(hModule, "SymEnumerateSymbolsW64")) != nullptr)
    {
        pThis->pMiniDumpWriteDump = GetProcAddress(hModule, "MiniDumpWriteDump");
        pThis->hModule = hModule;
        nResult = 1;
    }
    else
    {
        nResult = 0;
        if (bLoaded)
            FreeLibrary(hModule);
    }

    ReleaseSRWLockExclusive(&g_0000000141D64550);
    return nResult;
}
